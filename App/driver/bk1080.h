/* Copyright 2023 Dual Tachyon
 * https://github.com/DualTachyon
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 *     Unless required by applicable law or agreed to in writing, software
 *     distributed under the License is distributed on an "AS IS" BASIS,
 *     WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *     See the License for the specific language governing permissions and
 *     limitations under the License.
 */

#ifndef DRIVER_BK1080_H
#define DRIVER_BK1080_H

#include <stdbool.h>
#include <stdint.h>
#include "driver/bk1080-regs.h"

// TH 50 kHz mod: FM frequencies are stored in 10 kHz units (10125 = 101.25 MHz)
// and the BK1080 is tuned with a 50 kHz channel spacing.
// The legacy resident FM screen (ENABLE_FMRADIO_EMBEDDED, Service edition) keeps
// the official 100 kHz units and spacing.
#ifdef ENABLE_FMRADIO_EMBEDDED
#define BK1080_FREQ_STEP   1u      // one 100 kHz channel, in 100 kHz units
#define BK1080_FREQ_SCALE  1u      // band limits in 100 kHz units
#define BK1080_SPACE_BITS  0b01u   // SPACE = 100 kHz
#define BK1080_REG05_VOL   0x0A1Fu
#else
#define BK1080_FREQ_STEP   5u      // one 50 kHz channel, in 10 kHz units
#define BK1080_FREQ_SCALE  10u     // band limits in 10 kHz units
#define BK1080_SPACE_BITS  0b10u   // SPACE = 50 kHz
#define BK1080_REG05_VOL   0x0A2Fu
#endif

extern uint16_t BK1080_BaseFrequency;
extern uint16_t BK1080_FrequencyDeviation;

void BK1080_Init0(void);
void BK1080_Init(uint16_t Frequency, uint8_t band/*, uint8_t space*/);
uint16_t BK1080_ReadRegister(BK1080_Register_t Register);
void BK1080_WriteRegister(BK1080_Register_t Register, uint16_t Value);
void BK1080_Mute(bool Mute);
uint16_t BK1080_GetFreqLoLimit(uint8_t band);
uint16_t BK1080_GetFreqHiLimit(uint8_t band);
void BK1080_SetFrequency(uint16_t frequency, uint8_t band/*, uint8_t space*/);
void BK1080_GetFrequencyDeviation(uint16_t Frequency);

#endif

