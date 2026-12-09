/**
******************************************************************************
* @file    vg5603_configuration.h
* @author  IMG Application Team
* @brief   This file contains all the configuration for camera and mipi for the vg5603.c
*          driver.
******************************************************************************
* @attention
*
* <h2><center>&copy; COPYRIGHT(c) 2015 STMicroelectronics</center></h2>
*
* Redistribution and use in source and binary forms, with or without modification,
* are permitted provided that the following conditions are met:
*   1. Redistributions of source code must retain the above copyright notice,
*      this list of conditions and the following disclaimer.
*   2. Redistributions in binary form must reproduce the above copyright notice,
*      this list of conditions and the following disclaimer in the documentation
*      and/or other materials provided with the distribution.
*   3. Neither the name of STMicroelectronics nor the names of its contributors
*      may be used to endorse or promote products derived from this software
*      without specific prior written permission.
*
* THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
* AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
* IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
* DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
* FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
* DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
* SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
* CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
* OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
* OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
*
******************************************************************************
*/
/* Pre-Compliance Camera and MIPI tests
 * 1: Comment; 0: Uncomment (In all scenarios FRAME_PERIOD_944MS will be used)
 * Test A: FREQ_250MHZ Camera Streaming; MIPI IDLE State: 0; MIPI_OUTPUT: 1;  MIPI_NO_OUTPUT:0  (CAM ON, MIPI OFF)
 * Test B: FREQ_250MHZ Camera STBY state; MIPI IDLE State: 0; MIPI_OUTPUT: 1;  MIPI_NO_OUTPUT:0 (CAM OFF, MIPI OFF)
 * Test C: FREQ_250MHZ Camera STBY state; MIPI IDLE State: 1; MIPI_OUTPUT: 0;  MIPI_NO_OUTPUT:1 (CAM OFF, MIPI ON)
 * Test D: FREQ_200MHZ Camera Streaming; MIPI IDLE State: 0; MIPI_OUTPUT: 1;  MIPI_NO_OUTPUT:0  (CAM ON, MIPI OFF)
 */
/* Exported MACROS for Pre-compliance*/
//#define FREQ_250MHZ
#define FREQ_200MHZ
//#define MIPI_IDLE_STATE                         /*MIPI clock in idle state -> Disable continuous mode*/
#define MIPI_OUTPUT                               /*Default state of MIPI interface*/
//#define MIPI_NO_OUTPUT                          /*MIPI will run but there will be no activity on output interface*/
//#define FRAME_PERIOD_DEFAULT
#define FRAME_PERIOD_944MS                      /*Frame length for 944ms ~ 1FPS*/
/*0xe800 -> 1/((59392*2048)/160.8MHz) -> 1.32fps -> 944ms frame period*/

typedef struct {
  uint16_t addr;
  uint8_t data;
} addrDataTypeDef;

/* mipi programming 2 lines no bypass*/
const addrDataTypeDef VG5603_MIPI[]= {
#ifdef FREQ_250MHZ
  {0x02, ((16<<2 )| 1 | 2)}, // UIX4 4ns == 250MHz + swap P/N
#elif defined(FREQ_200MHZ)
  {0x02, ((20<<2 )| 1 | 2)}, // UIX4 5ns == 200MHz + swap P/N
#endif
  {0x04,0x02}, // CSI 2 LANES

  {0x05,0x01}, // swap P/N
  {0x06,0x01},

  {0x09, 0x03}, // swap P/N
  {0x0a, 0x01},

  {0x14, 0x42}, // no bypass   0x42 or 0x46 (swap 1-2)
#ifdef MIPI_OUTPUT
  {0x15, 0x00}, // polarity hsync vsync 6 high or 0 low
#elif defined MIPI_NO_OUTPUT
  {0x15, 0x80}, // polarity hsync vsync 6 high or 0 low
#endif
  {0x17, 0x2a}, // ROI1 raw8 payload 2a
  //   {0x18, 0x12}, // will filter embedded data if other than 12 ISL 30 OF here 00 MODIFIED

  {0x36, 0x20}, // comp
  {0x19, 0x0c}, // data selection 2a in 0x17 reg modified

  {0x1e, 0x08}, // don't care 2a is raw8
  {0x1f, 0x08}, // don't care
};


/* test patterm use case */
const addrDataTypeDef VG5603_TP[]= {
  {0x400 , 0x55}, //HDRRAMP
  {0x401 , 0x01}, //TESTPATTERN
  // cursor X 0x232 562 horizontal
//  {0x404 , 0x01}, //cursor
//  {0x405 , 0x00}, //cursor
//  {0x406 , 0xAA}, //cursor
//  {0x407 , 0x02}, //cursor
  {0x404 , 0x01}, //cursor
  {0x405 , 0x00}, //cursor
  {0x406 , 0x00}, //cursor
  {0x407 , 0x00}, //cursor
  //cursor Y 0x2AA 682 vertical
//  {0x408 , 0x01}, //cursor
//  {0x409 , 0x00}, //cursor
//  {0x40a , 0x32}, //cursor
//  {0x40b , 0x02}, //cursor
  {0x408 , 0x01}, //cursor
  {0x409 , 0x00}, //cursor
  {0x40a , 0x00}, //cursor
  {0x40b , 0x00}, //cursor

  {0x040C, 0x80}, // solid value
  {0x040D, 0x80}, // solid value
  {0x040E, 0x80},
  {0x040F, 0x80},
  {0x0410, 0x80},
  {0x0411, 0x80},
  {0x0412, 0x80},
  {0x0413, 0x80},
};

const addrDataTypeDef VG5603_Common[]= {
#ifdef FREQ_250MHZ
  // mipi rate
  {0x312,0xf0}, // 0x3f2 1000 0x00fa 250 modified
#elif defined FREQ_200MHZ
  {0x312,0xc8},
#endif
  {0x313,0x00},

  //flip y
  {0x302 , 0x02},

  // RAW8
  {0x30a , 0x08},
  //data type 8 bit payload 2a
  {0x30f , 0x2a},
  {0x310 , 0x12}, // in line with mipi embedded dada (ISL)
  {0x311 , 0x12}, // in line with mipi embedded dada (OF) def 0x30

  // CSI double lane
  {0x30c, 0xca}, // P/N swap
  {0x30d, 0x02},

  //ISL disable 0 enable 1
  {0x333 , 0x00}, // no isl

  //output image only 1, OF and IMG 2,  OF only 0 modified
  {0x335 , 1},

  //auto exposure on automatic 0
  {0x44C , 0x0},
  {0x43C , 0x25},

  {0x966 , 0x00}, // 16 vectors OF is 8 bytes * 16 = 128 bytes more
  {0x967 , 0x02}, // 16 vectors OF is 8 bytes * 16 = 128 bytes more

  //frame length 32768 *2048 @ 160.8Mhz => 417ms 2.4fps
  {0x458,0x00},
#ifdef FRAME_PERIOD_DEFAULT
  {0x459,0x80},
#elif defined FRAME_PERIOD_944MS
  {0x459, 0xe8},
#endif
#ifdef FREQ_250MHZ
  //line length  minimum 1560
  {0x300,0x00},
  {0x301,0x0a},
#elif defined FREQ_200MHZ
  {0x300,0x00},
  {0x301,0x0c},
#endif
#ifdef MIPI_IDLE_STATE
  {0x956, 0x0C},  /*Added register to keep the MIPI Clock in idle state*/
#endif
};

/**
  * @}
  */
