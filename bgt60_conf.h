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

#ifndef BGT60_CONF_H_
#define BGT60_CONF_H_

#include "bgt60.h"

#define BGT60_NUM_CONFIGS 1 
#define CONF_NUM_SLICES_PER_FRAME 1

#define CONF_START_FREQ_HZ (59000000000)
#define CONF_END_FREQ_HZ (60000000000)
#define CONF_NUM_SAMPLES_PER_CHIRP (64)
#define CONF_NUM_CHIRPS_PER_FRAME (1)
#define CONF_NUM_RX_ANTENNAS (1)
#define CONF_NUM_TX_ANTENNAS (1)
#define CONF_SAMPLE_RATE (1000000)
#define CONF_CHIRP_REPETION_TIME_S (0.000149938)
#define CONF_FRAME_REPETION_TIME_S (0.00997998)
#define CONF_FRAME_XFER_SIZE_WORDS (32)
#define CONF_NUM_REGS (39)
#define CONF_FRAME_SIZE_BYTES              BGT60_BYTE_SIZE_FACTOR(CONF_NUM_SAMPLES_PER_CHIRP * CONF_NUM_CHIRPS_PER_FRAME * CONF_NUM_RX_ANTENNAS)
#define CONF_SLICE_SIZE_BYTES              ((CONF_FRAME_SIZE_BYTES / CONF_NUM_SLICES_PER_FRAME) + 4)

extern  bgt60_config_t bgt60_configs[];

#endif
