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
/**
 * @file radar.h
 *
 * @brief Radar device interface
 * 
 */

#ifndef RADAR_H
#define RADAR_H

#ifdef __cplusplus
extern "C"
{
#endif // __cplusplus

#include <stddef.h>
#include <stdint.h>

#define RADAR_OK                            (0)
#define RADAR_ERROR                       (-1)      /** < Generic error code */
#define RADAR_ERROR_SPI_OPEN_FAILED       (-10)
#define RADAR_ERROR_SPI_CONFIG_FAILED     (-11)
#define RADAR_ERROR_GPIO_INIT_FAILED      (-12)

#define RADAR_ERROR_SLICE_INDEX_MISMATCH    (-14)
#define RADAR_ERROR_FRAME_COUNT_MISMATCH    (-15)
#define RADAR_ERROR_BUFFER_OVERFLOW         (-16)

#define RADAR_ERROR_STARTED_ALREADY         (-17)

#define RADAR_ERROR_I2C_COMM                (-18)


#define NUM_SLICES_PER_FRAME (1)
#define NUM_SAMPLES_PER_CHIRP (64)
#define NUM_CHIRPS_PER_FRAME  (1)
#define HEADER_SIZE (4)
#define SPI_PAYLOAD_SIZE (1536) // 64 samples *12 bit *16 frames =1536 bytes
#define SPI_PACKAGE_SIZE (SPI_PAYLOAD_SIZE + HEADER_SIZE)
#define ANTENNA_COUNT (1)
#define FRAME_LENGTH (((SPI_PAYLOAD_SIZE) * 2)/3 ) 
#define FIFO_FRAME_SIZE  (SPI_PAYLOAD_SIZE/3)
#define DOWN_SAMPLE_RATIO 2

typedef int status_t;


/**
* \brief This function opens and configures all peripherals required for communication
*        with the radar board.

*
* \param[in] spi_transfer_size  The size in number of bytes for each spi transaction.
*
* \return An error code indicating if the function succeeded. The following
*         error codes can occur:
*         - \ref RADAR_OK                      all peripherals were opened and 
*                                              confiugred successfully
*         - \ref RADAR_ERROR_SPI_OPEN_FAILED   opening spi peripheral failed
*         - \ref RADAR_ERROR_SPI_CONFIG_FAILED configuring spi failed
*         - \ref RADAR_ERROR_GPIO_INIT_FAILED  initializing gpio failed
*/
status_t radar_open(size_t spi_transfer_size);

/**
* \brief releases all opened peripherals.
*/
status_t radar_close();

/**
* \brief Pulls the reset line to the given state.
* 
* This function is basically only a wrapper for the gpio setter function for the 
* reset line. In order to reset the device this function must be called twice.
* The reset line must be pulled down with the parameter 0 and pulled up again with
* parameter 1. 
* \param[in] reset  The state of the reset line. 0 for low and 1 for high.
*
* \return An error code indicating if the function succeeded. The following
*         error codes can occur:
*         - \ref RADAR_OK                      
*         - \ref RADAR_ERROR   setting the reset line failed
*/
status_t radar_reset(int reset);

/**
* \brief Starts the data aquisition thread.
* 
* Calling this function starts a thread which does the fetching from
* spi into a thread safe buffer. When fetch is called data will be read
* from that buffer. 
*
* \return An error code indicating if the function succeeded. The following
*         error codes can occur:
*         - \ref RADAR_OK                      
*         - \ref RADAR_ERROR_STARTED_ALREADY radar start called already
*/
status_t radar_start();

/**
* \brief Stops the data aquisition thread.
* 
* \return An error code indicating if the function succeeded. The following
*         error codes can occur:
*         - \ref RADAR_OK                      
*/
status_t radar_stop();

/**
* \brief Fetches raw data into the given buffer. 
*
* The caller is responsible for allocating and providing the required buffer size.
* The buffer must be minimum of spi_transfer_size bytes given to \ref radar_open function.
* If \ref radar_start has not been called before calling \ref radar_fetch the fetch is executed
* synchronously. 
* This function is blocking and will wait until data is available until it returns.
* If the target device is in an undefined state, this function might block forever. 
* It is recommended to reset the target once before fetching data.

* \return An error code indicating if the function succeeded. The following
*         error codes can occur:
*         - \ref RADAR_OK  
*         - \ref RADAR_SLICE_INDEX_MISMATCH  sychnronisation lost, slice has been missed.
*         - \ref RADAR_FRAME_COUNT_MISMATCH  the expected frame count and the received frame count mismatch.
*/
status_t radar_fetch(void* data);

/**
 * \brief Enables test mode to verify spi communication.
 * \param[in] start  Setting start to 1 starts the specified mode, 0 ends it.
 *
 * \return An error code indicating if the function succeeded. The following
 *         error codes can occur:
 *         - \ref RADAR_OK 
 */
status_t radar_start_data_test_mode(int start);

/**
 * \brief Enables data forwarding mode. This is the mode to retrieve raw data from the sensor.
 * \param[in] start  Setting start to 1 starts the specified mode, 0 ends it.
 *
 * \return An error code indicating if the function succeeded. The following 
 *         error codes can occur:
 *         - \ref RADAR_OK 
 */
status_t radar_start_data_forwarding(int start);

/**
 * \brief Enables data presence sensing mode.
 * \param[in] start  Setting start to 1 starts the specified mode, 0 ends it.
 *
 * \return An error code indicating if the function succeeded. The following 
 *         error codes can occur:
 *         - \ref RADAR_OK 
 */
status_t radar_start_presence_mode(int start);


/**
 * \brief Checks current presence status.
 * 
 * \return  Any positive value indicates presence. 0 means no presence. Negative values indicate
 *           an error 
 */
status_t radar_get_presence_status();
size_t radar_get_num_frames();
#ifdef __cplusplus
} // extern "C"
#endif // __cplusplus


#endif // RADAR_H