/******************************************************************************
 * Copyright (C) 2014-2021 Infineon Technologies AG
 * All rights reserved.
 ******************************************************************************
 * This software contains proprietary information of Infineon Technologies AG.
 * Passing on and copying of this software, and communication of its contents
 * is not permitted without Infineon's prior written authorisation.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 ******************************************************************************/

#include <stdint.h>

#include "bgt60_conf.h"


// const uint32_t register_list[] = {
//    // 0x25005ef7UL, //55dB
//     //0x25706f7bUL, //48dB 
//     0x11e8270UL, 
//     0x3140210UL, 
//     0x9e967fdUL, 
//     0xb0805b4UL, 
//     0xdf0209fUL, 
//     0xf010700UL, 
//     0x11000000UL, 
//     0x13000000UL, 
//     0x15000000UL, 
//     0x17000be0UL, 
//     0x19000000UL, 
//     0x1b000000UL, 
//     0x1d000000UL, 
//     0x1f000b60UL, 
//     0x21130c51UL, 
//     0x234ff41fUL, 
//     0x25005ef7UL, 
//     0x2d000490UL, 
//     0x3b000480UL, 
//     0x49000480UL, 
//     0x57000480UL, 
//     0x5911be0eUL, 
//     0x5b4d6c0aUL, 
//     0x5d000000UL, 
//     0x5f787e1eUL, 
//     0x61c19a94UL, 
//     0x63000262UL, 
//     0x650002b2UL, 
//     0x67000040UL, 
//     0x69000000UL, 
//     0x6b000000UL, 
//     0x6d000000UL, 
//     0x6f0c1b10UL, 
//     0x7f000100UL, 
//     0x8f000100UL, 
//     0x9f000100UL, 
//     0xab000000UL, 
//     0xad000000UL, 
//     0xb7000000UL,    
//     0xFFFFFFFFUL 
// };////////////////
uint32_t register_list[] = { 
    0x11e8270UL,
    0x3140210UL,
    0x9e967fdUL,
    0xb0805b4UL,
    0xdf0209fUL,
    0xf010700UL,
    0x11000000UL,
    0x13000000UL,
    0x15000000UL,
    0x17000be0UL,
    0x19000000UL,
    0x1b000000UL,
    0x1d000000UL,
    0x1f000b60UL,
    0x21130c51UL,
    0x234ff41fUL,
    0x25005ef7UL,
    0x2d000490UL,
    0x3b000480UL,
    0x49000480UL,
    0x57000480UL,
    0x5911be0eUL,
    0x5b4d6c0aUL,
    0x5d000000UL,
    0x5f787e1eUL,
    0x61d50d4aUL,
    0x63000131UL,
    0x650002b2UL,
    0x67000040UL,
    0x69000000UL,
    0x6b000000UL,
    0x6d000000UL,
    0x6f0c1b10UL,
    0x7f000100UL,
    0x8f000100UL,
    0x9f000100UL,
    0xab000000UL, 
    0xad000000UL,
    0xb7000000UL, 
    0xFFFFFFFFUL };


bgt60_config_t bgt60_configs[] = 
{
    // vital 
    {
        .regs = register_list,
        .num_samples_per_chirp = CONF_NUM_SAMPLES_PER_CHIRP,
        .num_chirps_per_frame = CONF_NUM_CHIRPS_PER_FRAME,
        .num_rx_antennas = CONF_NUM_RX_ANTENNAS
    }
};


