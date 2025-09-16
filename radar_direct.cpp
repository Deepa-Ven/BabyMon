/* ============================================================================
 ** Copyright (C) 2014-2021 Infineon Technologies AG
 ** All rights reserved.
 ** ===========================================================================
 ** This software contains proprietary information of Infineon Technologies AG.
 ** Passing on and copying of this software, and communication of its contents
 ** is not permitted without Infineon's prior written authorisation.
 **
 ** THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 ** AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 ** IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 ** ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
 ** LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 ** CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 ** SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 ** INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 ** CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 ** ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 ** POSSIBILITY OF SUCH DAMAGE.
 ** ===========================================================================
 */


#include <stdio.h>
#include <stdbool.h>
#include <thread>
#include <mutex>
#include <cstring>
#include <unistd.h>
#include "radar.h"
#include "util.h"
#include "bgt60.h"
#include "bgt60_conf.h"
#include "bgt60_platform.h"
#include "SingleReaderSingleWriterRingBuffer.hpp"
#include <iostream>
#define RET_STATUS_ON_ERROR(status, msg, cleanup) if(status < 0) { fprintf(stderr, msg); cleanup; return status; } 
/* Buffer for BGT60 raw data */
using namespace std;
typedef struct spi_package_s
{    
    std::vector<uint8_t> payload;
} spi_package_t;

typedef struct radar_s
{
    size_t spi_transfer_size;

    uint8_t slice_index;
    uint16_t frame_count;
    uint8_t num_slices_per_frame;

    std::atomic<bool> is_started;
    SingleReaderSingleWriterRingBuffer<spi_package_t> buffer;
    std::thread data_thread;
    // std::thread presence_thread;
    uint8_t mode;
} radar_t;

static radar_t radar;
static bgt60_dev_t bgt60_dev;


static void readFrameData(void)
{
    static uint32_t slice_cnt = 0;
    static uint32_t buffer_idx = 0;
    static uint32_t cnt= 0;
//const uint32_t num_frames_buffered = CONF_NUM_FRAMES_BUFFERED;
    const uint32_t num_slices_per_frame = CONF_NUM_SLICES_PER_FRAME;
    try{
        spi_package_t package;
        package.payload.resize(radar.spi_transfer_size);
        if (bgt60_get_fifo_data(&bgt60_dev, package.payload.data()) == 0)
        {
            // printf("I got a 100 frames \n");
            package.payload[1] = slice_cnt & (num_slices_per_frame - 1);
             *(uint16_t *)&package.payload[2] = (slice_cnt / num_slices_per_frame) & 0xFFFF;
            //  for(int i = 0; i< 20;i++)
            //  {
            //     printf(" %02X ",package.payload[i]);
            //  }
            //  printf("\n");
            radar.buffer.try_push(package);
            buffer_idx++;
            slice_cnt++;
        }
        else
        {
            printf("spi fifo error  \n");
        }
    }
    catch(exception& e)
    {
      cout<<e.what()<<endl;             
    }
}


status_t radar_set_idle()
{
    return radar_start_data_forwarding(0);
}

status_t radar_open(size_t slice_size)
{
    bgt60_dev.spi_transfer = bgt60_platform_spi_transfer;
    bgt60_dev.reset = bgt60_platform_reset;
    bgt60_dev.slice_size = (uint16_t)slice_size;
    int status = 0;

    radar.spi_transfer_size = slice_size*3+4;
    radar.is_started = false;
    radar.buffer.resize(100, [=](spi_package_t& p)
        {
            p.payload.resize(radar.spi_transfer_size);
        });
    radar.num_slices_per_frame = CONF_NUM_SLICES_PER_FRAME;
    radar.slice_index = 0;
    radar.frame_count = 0;

    printf("Application started from radar_open\r\n");
    radar_reset(1);
    status = bgt60_platform_init(); 
    RET_STATUS_ON_ERROR(status, "Failed set rst gpio", radar_close());
   // bgt60_configs[0].regs[25] += 0xc8000<<1 ; // start freq + 500Mhz
   // printf("0x%x\n",bgt60_configs[0].regs[25]);
    status = bgt60_init(&bgt60_dev, bgt60_configs[0].regs);

    if(status != 0) {
        fprintf(stderr, "Failed init bgt60 driver status code %d\n", status);
        radar_close();
        return RADAR_ERROR;
    }

    return status;
}

status_t radar_close()
{
    status_t status = radar_stop();
    bgt60_platform_deinit();
    return status;
}

status_t radar_reset(int reset)
{
    radar.slice_index = 0;
    radar.frame_count = 0;
    if(reset)
    bgt60_platform_reset();
    return 0;
}

void spi_data_thread()
{
    while(radar.is_started)
    {
        if(bgt60_platform_wait_interrupt() > 0 )
        {
            readFrameData();
        }
        usleep(50);
    }
    printf(" stopped spi thread \n");
}

status_t radar_start()
{
    radar_start_data_forwarding(1);
    if(!radar.is_started)
    {
        std::thread data_thread(spi_data_thread);
        radar.data_thread = std::move(data_thread);
        radar.is_started = true;
        return RADAR_OK;
    }

    return RADAR_ERROR_STARTED_ALREADY;
}

status_t radar_stop()
{
     radar_start_data_forwarding(0);
    if(radar.is_started)
    {
        radar.is_started = false;
        radar.data_thread.join(); 
        radar.buffer.reset();
    }
    return 0;
}

status_t radar_fetch(void* data)
{
    status_t status = 0;
    if(radar.is_started) 
    {
        try{
            uint8_t* pdata = new uint8_t [SPI_PACKAGE_SIZE];
            //asynchrounous mode
            //fetch from buffer
            radar.buffer.wait_fill(1);
            spi_package_t package;
      
            radar.buffer.try_pop(package);
                
            // pdata = package.payload.data();
            std::memcpy(pdata, package.payload.data(), radar.spi_transfer_size);
            unpack_raw12(&pdata[HEADER_SIZE], SPI_PAYLOAD_SIZE, (uint16_t*) data);  


            uint8_t GSR0 = pdata[0];
            uint8_t slice_index = pdata[1];
            uint16_t frame_count = (pdata[3] << 8) | (pdata[2]);

            delete [] pdata;


            // printf("I got %d frames \n",frame_count);
            if(radar.slice_index != slice_index)
            {
                fprintf(stderr, "RADAR_ERROR_SLICE_INDEX_MISMATCH (%d)\n desired %d vs real %d\n", radar.buffer.fill(),radar.slice_index , slice_index);
                // status = RADAR_ERROR_SLICE_INDEX_MISMATCH;
                // radar.slice_index = slice_index;//NN
            }

            if(radar.frame_count != frame_count)
            {
                fprintf(stderr, "RADAR_ERROR_FRAME_COUNT_MISMATCH (%d)\n desired %d vs real %d\n", radar.buffer.fill(),radar.frame_count , frame_count);
                // status = RADAR_ERROR_FRAME_COUNT_MISMATCH;
                // radar.frame_count = frame_count;

            }    

            radar.slice_index = (radar.slice_index + 1) % radar.num_slices_per_frame;

            if(radar.slice_index == 0)
                radar.frame_count++;

        }
        catch(exception& e)
        {
          cout<<e.what()<<endl;    
        //   if (status != 0)
        //   {
        //     radar_stop();       
        //     radar_reset(0);
        //     radar_start();  
        //   }
       
        }
    //check GSR0
    }
    else
    {
        return RADAR_ERROR;
    }
    return status;
}

status_t radar_start_data_test_mode(int start)
{
    printf("radar_start_data_test_mode\n");
    return (status_t)bgt60_enable_data_test_mode(&bgt60_dev, start);
}

status_t radar_start_data_forwarding(int start)
{
    printf("radar_start_data_forwarding %d\n",start);
    return (status_t)bgt60_frame_start(&bgt60_dev, start);
}

status_t radar_start_presence_mode(int start)
{
    return RADAR_ERROR;
}

status_t radar_get_presence_status()
{
    return RADAR_ERROR;
}
