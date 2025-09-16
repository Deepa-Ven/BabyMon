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
#include "util.h"

void unpack_raw12(uint8_t* src, uint32_t count, uint16_t* dst)
{
    for (uint_fast32_t i = 0; i < count; i += 3)
    {
        *(dst++) = (src[i + 0] << 4) | (src[i + 1] >> 4);
        *(dst++) = ((src[i + 1] & 15) << 8) | (src[i + 2]);
    }
}


uint16_t get_next_test_word(void)
{
	static uint16_t shift_register = 0x0001;

	uint16_t current_value = shift_register;
	uint16_t next_value = (shift_register >>  1) |
                          (((shift_register << 11) ^
                           (shift_register << 10) ^
                           (shift_register <<  9) ^
                           (shift_register <<  3)) & 0x0800);

    shift_register = next_value;
    return current_value;
}

