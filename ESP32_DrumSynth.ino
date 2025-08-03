//Mozzi 1.1.2
//U8g2 2.35.30
//ESP32 2.0.17

#define Disp_Font u8g2_font_amstrad_cpc_extended_8f
#define ESP32_AUDIO_OUT_MODE PT8211_DAC
//#define MOZZI_I2S_PIN_BCK 26
//#define MOZZI_I2S_PIN_WS  15
//#define MOZZI_I2S_PIN_DATA 33
//#define MOZZI_I2S_PORT I2S_NUM_0
       

#define A0_meter 39
#define A1_meter 34
#define A2_meter 35
#define A3_meter 32
#define A4_meter 14/*12*/
#define A5_meter 27

#define cross_button_up 13
#define cross_button_down 19
#define cross_button_left 23
#define cross_button_right 18

#define button_0 5
#define button_1 17
#define button_2 16
#define button_3 4

#include <Arduino.h>
#include <U8g2lib.h>
#define CONTROL_RATE 1024

#ifdef U8X8_HAVE_HW_SPI
#include <SPI.h>
#endif
#ifdef U8X8_HAVE_HW_I2C
#include <Wire.h>
#endif

void TaskBlink( void *pvParameters );

U8G2_SSD1309_128X64_NONAME0_F_4W_SW_SPI u8g2(U8G2_R0, /* clock=*/ 22, /* data=*/ 21, /* cs=*/ 15, /* dc=*/ 2, /* reset=*/ 17);

#define SECONDS 4;

boolean const pat_drum0[8][16] = {    //
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}, //kick
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}, //snare3
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}, //snare4
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}, //hihat1
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}, //hihat2
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}, //clap1
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}, //water1
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}  //snap1
};

boolean const pat_drum2[8][16] = {   //fire
  { 1, 0, 0, 0, 0, 0, 0, 0 , 1, 0, 0, 0, 0, 0, 0, 0}, //kick
  { 0, 0, 0, 0, 1, 0, 0, 0 , 0, 0, 0, 0, 1, 0, 0, 0}, //snare3
  { 0, 0, 0, 0, 1, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}, //snare4
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 1, 0}, //hihat1
  { 1, 0, 1, 1, 1, 1, 1, 1 , 1, 0, 1, 1, 1, 1, 1, 1}, //hihat2
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 1, 0}, //clap1
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}, //water1
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}  //snap1
};

boolean const pat_drum3[8][16] = {   // 1000Knives
  { 1, 1, 0, 0, 0, 0, 0, 0 , 1, 1, 0, 0, 0, 0, 0, 0}, //kick
  { 0, 0, 0, 0, 1, 0, 0, 0 , 0, 0, 0, 0, 1, 0, 0, 0}, //snare3
  { 0, 0, 0, 0, 1, 0, 0, 0 , 0, 0, 0, 0, 1, 0, 0, 0}, //snare4
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 1, 0}, //hihat1
  { 0, 0, 1, 1, 0, 0, 0, 1 , 0, 0, 1, 1, 0, 0, 0, 1}, //hihat2
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 1, 0}, //clap1
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 1, 0, 0, 0, 0, 0, 0}, //water1
  { 0, 0, 0, 0, 1, 0, 0, 0 , 0, 0, 0, 0, 1, 0, 0, 0}  //snap1
};

boolean const pat_drum4[8][16] = {   // Rydeen
  { 1, 0, 0, 0, 1, 0, 0, 0 , 1, 0, 0, 0, 1, 0, 0, 0}, //kick
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}, //snare3
  { 0, 0, 0, 0, 1, 0, 0, 0 , 0, 0, 0, 0, 1, 0, 0, 0}, //snare4
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}, //hihat1
  { 1, 0, 1, 1, 1, 0, 1, 1 , 1, 0, 1, 1, 1, 0, 1, 1}, //hihat2
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}, //clap1
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}, //water1
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}  //snap1
};

boolean const pat_drum5[8][16] = {   // ballet
  { 1, 0, 0, 0, 0, 0, 0, 0 , 1, 0, 1, 0, 0, 0, 0, 0}, //kick
  { 0, 0, 0, 0, 1, 0, 0, 0 , 0, 0, 0, 0, 1, 0, 0, 0}, //snare3
  { 0, 0, 0, 0, 1, 0, 0, 0 , 0, 0, 0, 0, 1, 0, 0, 0}, //snare4
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}, //hihat1
  { 1, 0, 1, 1, 1, 0, 1, 1 , 1, 0, 1, 1, 1, 0, 1, 1}, //hihat2
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}, //clap1
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}, //water1
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}  //snap1
};

boolean const pat_drum6[8][16] = {   // youve
  { 1, 0, 0, 0, 1, 0, 0, 0 , 1, 1, 0, 0, 1, 0, 0, 0}, //kick
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}, //snare3
  { 0, 0, 0, 0, 1, 0, 0, 0 , 0, 0, 0, 0, 1, 0, 0, 0}, //snare4
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}, //hihat1
  { 1, 1, 1, 1, 1, 1, 1, 1 , 1, 1, 1, 1, 1, 1, 1, 1}, //hihat2
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}, //clap1
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}, //water1
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}  //snap1
};

boolean const pat_drum7[8][16] = {    //tech
  { 1, 0, 0, 0, 1, 0, 0, 0 , 1, 0, 0, 0, 1, 0, 0, 0}, //kick
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}, //snare3
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}, //snare4
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}, //hihat1
  { 1, 0, 1, 1, 1, 0, 1, 1 , 1, 0, 1, 1, 1, 0, 1, 1}, //hihat2
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}, //clap1
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}, //water1
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}  //snap1
};

boolean const pat_drum8[8][16] = {    //kyun
  { 1, 0, 1, 0, 0, 0, 0, 0 , 1, 0, 0, 0, 0, 0, 0, 0}, //kick
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 1, 0, 0, 0, 1, 0}, //snare3
  { 0, 0, 0, 0, 1, 0, 0, 0 , 0, 0, 0, 0, 1, 0, 0, 0}, //snare4
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}, //hihat1
  { 1, 0, 1, 0, 1, 0, 1, 0 , 1, 0, 1, 0, 1, 0, 1, 0}, //hihat2
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}, //clap1
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}, //water1
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}  //snap1
};

boolean const pat_drum9[8][16] = {    //Ongaku
  { 1, 0, 0, 0, 0, 0, 1, 0 , 1, 0, 0, 0, 0, 0, 0, 0}, //kick
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}, //snare3
  { 0, 0, 0, 0, 1, 0, 1, 0 , 0, 0, 0, 0, 1, 0, 0, 0}, //snare4
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}, //hihat1
  { 1, 0, 1, 0, 0, 0, 1, 0 , 1, 0, 1, 0, 1, 0, 0, 0}, //hihat2
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}, //clap1
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}, //water1
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}  //snap1
};

boolean const pat_drum10[8][16] = {    //
  { 1, 0, 0, 0, 0, 0, 1, 0 , 1, 1, 0, 0, 0, 0, 0, 0}, //kick
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}, //snare3
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 1, 1, 0, 0, 1, 0}, //snare4
  { 1, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 1, 1, 0, 0, 1, 0}, //hihat1
  { 1, 1, 1, 1, 1, 1, 1, 1 , 1, 1, 1, 1, 1, 1, 1, 1}, //hihat2
  { 1, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}, //clap1
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}, //water1
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}  //snap1
};

boolean const pat_drum1[8][16] = {    //
  { 0, 1, 1, 0, 1, 1, 0, 1 , 1, 0, 0, 1, 0, 0, 0, 0}, //kick
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}, //snare3
  { 0, 1, 0, 0, 1, 0, 0, 1 , 0, 0, 0, 1, 0, 0, 0, 0}, //snare4
  { 1, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}, //hihat1
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 1, 1, 1, 1}, //hihat2
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}, //clap1
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}, //water1
  { 1, 0, 0, 1, 0, 0, 1, 0 , 0, 1, 1, 0, 1, 1, 1, 1}  //snap1
};

boolean seq_drum[8][16] = {   //
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}, //kick
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}, //snare3
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}, //snare4
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}, //hihat1
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}, //hihat2
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}, //clap1
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}, //water1
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}  //snap1
};

///////////////////////////////////////////////////////
int const pat_melo0[4][16] = {
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}
};

boolean const pat_melo_trig0[4][16] = {
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}
};

///////////////////////////////////////////////////////
int const pat_melo2[4][16] = {
  { 43, 0, 45, 0, 47, 0, 0, 38 , 0, 38, 40, 0, 38, 0, 40, 0},
  { 55, 0, 57, 0, 59, 0, 0, 50 , 0, 50, 52, 0, 50, 0, 52, 0},
  { 67, 0, 69, 0, 71, 0, 0, 62 , 0, 62, 64, 0, 62, 0, 64, 0},
  { 79, 0, 81, 0, 83, 0, 0, 74 , 0, 74, 76, 0, 74, 0, 76, 0}
};

boolean const pat_melo_trig2[4][16] = {
  { 1, 0, 1, 0, 1, 0, 0, 1 , 0, 1, 1, 0, 1, 0, 1, 0},
  { 1, 0, 1, 0, 1, 0, 0, 1 , 0, 1, 1, 0, 1, 0, 1, 0},
  { 1, 0, 1, 0, 1, 0, 0, 1 , 0, 1, 1, 0, 1, 0, 1, 0},
  { 1, 0, 1, 0, 1, 0, 0, 1 , 0, 1, 1, 0, 1, 0, 1, 0}
};

///////////////////////////////////////////////////////
int const pat_melo3[4][16] = {
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}
};

boolean const pat_melo_trig3[4][16] = {
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}
};

///////////////////////////////////////////////////////
int const pat_melo4[4][16] = {
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}
};

boolean const pat_melo_trig4[4][16] = {
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}
};

///////////////////////////////////////////////////////
int const pat_melo5[4][16] = {
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}
};

boolean const pat_melo_trig5[4][16] = {
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}
};

///////////////////////////////////////////////////////
int const pat_melo6[4][16] = {
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}
};

boolean const pat_melo_trig6[4][16] = {
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}
};

///////////////////////////////////////////////////////
int const pat_melo7[4][16] = {
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}
};

boolean const pat_melo_trig7[4][16] = {
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}
};

///////////////////////////////////////////////////////
int const pat_melo8[4][16] = {
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}
};

boolean const pat_melo_trig8[4][16] = {
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}
};

///////////////////////////////////////////////////////
int const pat_melo9[4][16] = {
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}
};

boolean const pat_melo_trig9[4][16] = {
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}
};

///////////////////////////////////////////////////////
int const pat_melo10[4][16] = {
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}
};

boolean const pat_melo_trig10[4][16] = {
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}
};

///////////////////////////////////////////////////////
int const pat_melo1[4][16] = {
  { 0,84,86, 0,84,86, 0,94 ,93, 0, 0,89, 0, 0, 0, 0},
  { 0,72,74, 0,72,74, 0,82 ,81, 0, 0,77, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}
};

boolean const pat_melo_trig1[4][16] = {
  { 0, 1, 1, 0, 1, 1, 0, 1 , 1, 0, 0, 1, 0, 0, 0, 0},
  { 0, 1, 1, 0, 1, 1, 0, 1 , 1, 0, 0, 1, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}
};

///////////////////////////////////////////////////////
int seq_melo[4][16] = {
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}
};

boolean seq_melo_trig[4][16] = {
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0},
  { 0, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, 0, 0, 0, 0, 0}
};


String note_name[] = {"C_", "C#", "D_", "D#", "E_", "F_", "F#", "G_", "G#", "A_", "A#", "B_"};
String oct_name[] =  {"00", "01", "02", "03", "04", "05", "06", "07", "08", "09", "10", "11", "12"};

String seq_drum_kick =   "----------------";
String seq_drum_snare3 = "----------------";
String seq_drum_snare4 = "----------------";
String seq_drum_hihat1 = "----------------";
String seq_drum_hihat2 = "----------------";
String seq_drum_clap1 =  "----------------";
String seq_drum_water1 = "----------------";
String seq_drum_snap1 =  "----------------";

String seq_melo_oct0_8 = "";
String seq_melo_key0_8 = "";
String seq_melo_oct1_8 = "";
String seq_melo_key1_8 = "";
String seq_melo_oct2_8 = "";
String seq_melo_key2_8 = "";
String seq_melo_oct3_8 = "";
String seq_melo_key3_8 = "";

String seq_melo_oct0_16 = "";
String seq_melo_key0_16 = "";
String seq_melo_oct1_16 = "";
String seq_melo_key1_16 = "";
String seq_melo_oct2_16 = "";
String seq_melo_key2_16 = "";
String seq_melo_oct3_16 = "";
String seq_melo_key3_16 = "";

#include <MozziGuts.h> // Mozziの基本ヘッダファイル
#include <Oscil.h> // オシレータのテンプレート
#include <mozzi_rand.h>
#include <ADSR.h>                      //エンベロープ
ADSR <AUDIO_RATE, AUDIO_RATE> envB0;
ADSR <AUDIO_RATE, AUDIO_RATE> envB1;
ADSR <AUDIO_RATE, AUDIO_RATE> envB2;
ADSR <AUDIO_RATE, AUDIO_RATE> envB3;
ADSR <AUDIO_RATE, AUDIO_RATE> envB4;
ADSR <AUDIO_RATE, AUDIO_RATE> envB5;
ADSR <AUDIO_RATE, AUDIO_RATE> envB6;
ADSR <AUDIO_RATE, AUDIO_RATE> envB7;

#include <mozzi_midi.h>
#include <Portamento.h>
//Portamento <CONTROL_RATE, AUDIO_RATE> aPortamentoA;

#include <Line.h> // for smooth transitions
Line <long> aGliss;

#include <Smooth.h>
const unsigned int AUDIO_STEPS_PER_CONTROL = AUDIO_RATE / CONTROL_RATE;
float smoothness = 0.01f;
Smooth <unsigned int> aSmooth(smoothness); // to smooth frequency for aSin1
volatile unsigned int freq1;

long audio_steps_per_gliss = AUDIO_RATE / 64; // ie. 4 glisses per second
long control_steps_per_gliss = CONTROL_RATE / 4;
long gliss_start;
long gliss_end;

#include <tables/SQUARE_NO_ALIAS_2048_int8.h>
#include <tables/TRIANGLE_DIST_CUBED_2048_int8.h>
//#include <tables/triangle_warm8192_int8.h>
#include <tables/SMOOTHSQUARE8192_int8.h>

#include "tables/snaretable.h"
#include "tables/kicktable.h"
#include "tables/hihattable.h"
#include "tables/clap2.h"
#include "tables/snare2.h"
#include "tables/snare3.h"
#include "tables/snare4.h"
#include "tables/noise2.h"
#include "tables/noise3.h"

#include "tables/test1.h"
#include "tables/test2.h"
#include "tables/test3.h"

#include "tables/snap1.h"
#include "tables/kick9.h"
#include "tables/chihat2.h"
#include "tables/water1.h"

Oscil <TRIANGLE_DIST_CUBED_2048_NUM_CELLS, AUDIO_RATE> triWarm0(TRIANGLE_DIST_CUBED_2048_DATA);
Oscil <TRIANGLE_DIST_CUBED_2048_NUM_CELLS, AUDIO_RATE> triWarm1(TRIANGLE_DIST_CUBED_2048_DATA);
Oscil <TRIANGLE_DIST_CUBED_2048_NUM_CELLS, AUDIO_RATE> triWarm2(TRIANGLE_DIST_CUBED_2048_DATA);
Oscil <TRIANGLE_DIST_CUBED_2048_NUM_CELLS, AUDIO_RATE> triWarm3(TRIANGLE_DIST_CUBED_2048_DATA);
/*
  Oscil <TRIANGLE_DIST_CUBED_2048_NUM_CELLS, AUDIO_RATE> triWarm4(TRIANGLE_DIST_CUBED_2048_DATA);
  Oscil <TRIANGLE_DIST_CUBED_2048_NUM_CELLS, AUDIO_RATE> triWarm5(TRIANGLE_DIST_CUBED_2048_DATA);
  Oscil <TRIANGLE_DIST_CUBED_2048_NUM_CELLS, AUDIO_RATE> triWarm6(TRIANGLE_DIST_CUBED_2048_DATA);
  Oscil <TRIANGLE_DIST_CUBED_2048_NUM_CELLS, AUDIO_RATE> triWarm7(TRIANGLE_DIST_CUBED_2048_DATA);

  //Oscil <SMOOTHSQUARE8192_NUM_CELLS, AUDIO_RATE> triWarm4(SMOOTHSQUARE8192_DATA);
  Oscil <SMOOTHSQUARE8192_NUM_CELLS, AUDIO_RATE> triWarm5(SMOOTHSQUARE8192_DATA);
  Oscil <SMOOTHSQUARE8192_NUM_CELLS, AUDIO_RATE> triWarm6(SMOOTHSQUARE8192_DATA);
  Oscil <SMOOTHSQUARE8192_NUM_CELLS, AUDIO_RATE> triWarm7(SMOOTHSQUARE8192_DATA);

  Oscil <SMOOTHSQUARE8192_NUM_CELLS, AUDIO_RATE> triWarm8(SMOOTHSQUARE8192_DATA);
*/
#include <Sample.h> // Sample template
Sample <SNARETABLE_NUM_CELLS, AUDIO_RATE> snare(SNARETABLE_DATA);
Sample <KICKTABLE_NUM_CELLS, AUDIO_RATE> kick(KICKTABLE_DATA);
Sample <HIHATTABLE_NUM_CELLS, AUDIO_RATE> hihat1(HIHATTABLE_DATA);
Sample <clap2_NUM_CELLS, AUDIO_RATE> clap(clap2_DATA);

Sample <test1_NUM_CELLS, AUDIO_RATE> test1(test1_DATA);
Sample <test2_NUM_CELLS, AUDIO_RATE> test2(test2_DATA);
Sample <test3_NUM_CELLS, AUDIO_RATE> test3(test3_DATA);

Sample <snare2_NUM_CELLS, AUDIO_RATE> snare2(snare2_DATA);
Sample <snare3_NUM_CELLS, AUDIO_RATE> snare3(snare3_DATA);
Sample <snare4_NUM_CELLS, AUDIO_RATE> snare4(snare4_DATA);

Sample <snap1_NUM_CELLS, AUDIO_RATE> snap1(snap1_DATA);
Sample <kick9_NUM_CELLS, AUDIO_RATE> kick9(kick9_DATA);
Sample <chihat2_NUM_CELLS, AUDIO_RATE> hihat2(chihat2_DATA);

Sample <water1_NUM_CELLS, AUDIO_RATE> water1(water1_DATA);

Sample <noise2_NUM_CELLS, AUDIO_RATE> noise2(noise2_DATA);
Sample <noise3_NUM_CELLS, AUDIO_RATE> noise3(noise3_DATA);

// トリガー(発音タイミング)のためのヘッダ
#include <EventDelay.h>
EventDelay kTriggerDelay;
EventDelay kTriggerDelay1;

#include <StateVariable.h>

StateVariable <LOWPASS> svf;

// スムースに値を変化させるためのヘッダ

int master_count = 0;
int kleady = 0;
byte pin5;
byte pulse;
int tempo;
int tempo1 = 0;
bool trigger;
byte check;       //パルスの立ち上がりの判定用

int cursor_x_drum = 0;
int cursor_y_drum = 0;
int cursor_x_melo_12 = 0;
int cursor_y_melo_12 = 0;
int cursor_x_melo_34 = 0;
int cursor_y_melo_34 = 0;
int cursor_select = 0;
int Pat_Num = 0;
int pat_select = 0;
int SwHld = 0;
int PlayHld = 0;
int PlayMode = 0;

int attack_time = 5;
int decay_time  = 0;
int sustain_time = 0;
int release_time = 0;

void setup() {
  vTaskDelay(500);
  u8g2.begin();
  u8g2.setBusClock(400000000); ////
  startMozzi(CONTROL_RATE);
  kTriggerDelay.start(100);// トリガーのタイミング指定(100ms)
  set_freq();
  u8g2.setFontMode(1);
  u8g2.enableUTF8Print();
  u8g2.setFontDirection(0);

  xTaskCreatePinnedToCore(
    TaskBlink
    ,  "TaskBlink"   // A name just for humans
    ,  16384  // This stack size can be checked & adjusted by reading the Stack Highwater
    ,  NULL
    ,  2  // Priority, with 3 (configMAX_PRIORITIES - 1) being the highest, and 0 being the lowest.
    ,  NULL
    ,  0);
}

void updateControl() {
  decay_time   = map(mozziAnalogRead(A2_meter), 0, 4095, 500, 5);
  sustain_time = map(mozziAnalogRead(A3_meter), 0, 4095, 500, 5);
  release_time = map(mozziAnalogRead(A4_meter), 0, 4095, 500, 5);

  if (kTriggerDelay.ready()) {
    if (PlayMode) {
      drum_part();
      melo_part();

      master_count += 1;
      if (master_count == 16) {
        master_count = 0;
      }
    }
    else {
              master_count = 0;
    }
    kTriggerDelay.start(map(mozziAnalogRead(A0_meter), 0, 4096, 10, 500));
    //kTriggerDelay.start(map(/*mozziAnalogRead(39)*/1024, 0, 4096, 10, 500));
  }//  kTrigger if文終わり
}     //void updateControl()終わり

float gain = 30;

int updateAudio() {
  envB0.update();
  envB1.update();
  envB2.update();
  envB3.update();
  envB4.update();
  //triWarm1.setPhaseInc(aGliss.next());
  int smoothedFreq = aSmooth.next(freq1);
  //  int low=(svf.next((envB2.next()*(triWarm2.next()>>4))>>3));

  int code = envB0.next() * (triWarm0.next() >> 8) + envB1.next() * (triWarm1.next() >> 8) + envB2.next() * (triWarm2.next() >> 8) + envB3.next() * (triWarm3.next() >> 8);
  return ( (code >> 2) + snare3.next() + snare4.next() + snap1.next() + +kick9.next() + (hihat1.next()) + (hihat2.next()) + clap.next() + water1.next() ) * gain;
}

void loop() {
  audioHook();
}

void TaskBlink(void *pvParameters)  // This is a task.
{
 int ii, jj;
  (void) pvParameters;

  u8g2.begin();
  set_pinmode();

  for (;;) // A Task shall never return or exit.
  {
    cursor_select = map(mozziAnalogRead(A1_meter), 0, 2047, 0, 2);
    switch (cursor_select) {
      case 2: //0:
        drum_seq_disp();
        break;
      case 1:
        melo_seq_disp_12();
        break;
      case 0: //2:
        melo_seq_disp_34();
        break;
      default:
        drum_seq_disp();
        break;
    }
    if (digitalRead(button_2)) {
        if (SwHld == 0) {
            SwHld = 1;
            Pat_Num += 1;
            if (Pat_Num > 9) Pat_Num = 0;
            switch (Pat_Num) {
              case 1:
                for (ii = 0; ii < 8; ii++){
                   for (jj = 0; jj < 16; jj++) {
                       seq_drum[ii][jj] = pat_drum1[ii][jj];
                   }
                }
                for (ii = 0; ii < 4; ii++){
                   for (jj = 0; jj < 16; jj++) {
                       seq_melo[ii][jj] =  pat_melo1[ii][jj];
                       seq_melo_trig[ii][jj] = pat_melo_trig1[ii][jj];
                   }
                 }
                 break;
              case 2:
                for (ii = 0; ii < 8; ii++){
                   for (jj = 0; jj < 16; jj++) {
                       seq_drum[ii][jj] = pat_drum2[ii][jj];
                   }
                }
                for (ii = 0; ii < 4; ii++){
                   for (jj = 0; jj < 16; jj++) {
                       seq_melo[ii][jj] =  pat_melo2[ii][jj];
                       seq_melo_trig[ii][jj] = pat_melo_trig2[ii][jj];
                   }
                }
                break;
              case 3:
                for (ii = 0; ii < 8; ii++){
                   for (jj = 0; jj < 16; jj++) {
                       seq_drum[ii][jj] = pat_drum3[ii][jj];
                   }
                }
                for (ii = 0; ii < 4; ii++){
                   for (jj = 0; jj < 16; jj++) {
                       seq_melo[ii][jj] =  pat_melo3[ii][jj];
                       seq_melo_trig[ii][jj] = pat_melo_trig3[ii][jj];
                   }
                }
                break;
              case 4:
                for (ii = 0; ii < 8; ii++){
                   for (jj = 0; jj < 16; jj++) {
                       seq_drum[ii][jj] = pat_drum4[ii][jj];
                   }
                }
                for (ii = 0; ii < 4; ii++){
                   for (jj = 0; jj < 16; jj++) {
                       seq_melo[ii][jj] =  pat_melo4[ii][jj];
                       seq_melo_trig[ii][jj] = pat_melo_trig4[ii][jj];
                   }
                }
                break;
              case 5:
                for (ii = 0; ii < 8; ii++){
                   for (jj = 0; jj < 16; jj++) {
                       seq_drum[ii][jj] = pat_drum5[ii][jj];
                   }
                }
                for (ii = 0; ii < 4; ii++){
                   for (jj = 0; jj < 16; jj++) {
                       seq_melo[ii][jj] =  pat_melo5[ii][jj];
                       seq_melo_trig[ii][jj] = pat_melo_trig5[ii][jj];
                   }
                }
                break;
              case 6:
                for (ii = 0; ii < 8; ii++){
                   for (jj = 0; jj < 16; jj++) {
                       seq_drum[ii][jj] = pat_drum6[ii][jj];
                   }
                }
                for (ii = 0; ii < 4; ii++){
                   for (jj = 0; jj < 16; jj++) {
                       seq_melo[ii][jj] =  pat_melo6[ii][jj];
                       seq_melo_trig[ii][jj] = pat_melo_trig6[ii][jj];
                   }
                }
                break;
              case 7:
                for (ii = 0; ii < 8; ii++){
                   for (jj = 0; jj < 16; jj++) {
                       seq_drum[ii][jj] = pat_drum7[ii][jj];
                   }
                }
                for (ii = 0; ii < 4; ii++){
                   for (jj = 0; jj < 16; jj++) {
                       seq_melo[ii][jj] =  pat_melo7[ii][jj];
                       seq_melo_trig[ii][jj] = pat_melo_trig7[ii][jj];
                   }
                }
                break;
              case 8:
                for (ii = 0; ii < 8; ii++){
                   for (jj = 0; jj < 16; jj++) {
                       seq_drum[ii][jj] = pat_drum8[ii][jj];
                   }
                }
                for (ii = 0; ii < 4; ii++){
                   for (jj = 0; jj < 16; jj++) {
                       seq_melo[ii][jj] =  pat_melo8[ii][jj];
                       seq_melo_trig[ii][jj] = pat_melo_trig8[ii][jj];
                   }
                }
                break;
              case 9:
                for (ii = 0; ii < 8; ii++){
                   for (jj = 0; jj < 16; jj++) {
                       seq_drum[ii][jj] = pat_drum9[ii][jj];
                   }
                }
                for (ii = 0; ii < 4; ii++){
                   for (jj = 0; jj < 16; jj++) {
                       seq_melo[ii][jj] =  pat_melo9[ii][jj];
                       seq_melo_trig[ii][jj] = pat_melo_trig9[ii][jj];
                   }
                }
                break;
              case 10:
                for (ii = 0; ii < 8; ii++){
                   for (jj = 0; jj < 16; jj++) {
                       seq_drum[ii][jj] = pat_drum10[ii][jj];
                   }
                }
                for (ii = 0; ii < 4; ii++){
                   for (jj = 0; jj < 16; jj++) {
                       seq_melo[ii][jj] =  pat_melo10[ii][jj];
                       seq_melo_trig[ii][jj] = pat_melo_trig10[ii][jj];
                   }
                }
                break;
              case 0:
              default:
                for (ii = 0; ii < 8; ii++){
                   for (jj = 0; jj < 16; jj++) {
                       seq_drum[ii][jj] = pat_drum0[ii][jj];
                   }
                }
                for (ii = 0; ii < 4; ii++){
                   for (jj = 0; jj < 16; jj++) {
                       seq_melo[ii][jj] =  pat_melo0[ii][jj];
                       seq_melo_trig[ii][jj] = pat_melo_trig0[ii][jj];
                   }
                }
                break;
            }
        }
    }
    else {
        SwHld = 0;
    }

    if (digitalRead(button_3)) {
        if (PlayHld == 0) {
            PlayHld = 1;
            if(PlayMode  ==0 ) PlayMode = 1;
            else               PlayMode = 0;
        }
    }
    else {
        PlayHld = 0;
    }

    vTaskDelay(10);
  }  //for(;;)終わり
}

void set_drum_seq() {

  if (digitalRead(cross_button_up))cursor_y_drum += -1;
  if (digitalRead(cross_button_down))cursor_y_drum += 1;
  if (digitalRead(cross_button_right))cursor_x_drum += 1;
  if (digitalRead(cross_button_left))cursor_x_drum += -1;
  if (cursor_x_drum < 0)cursor_x_drum = 0;
  if (cursor_x_drum > 15)cursor_x_drum = 15;
  if (cursor_y_drum < 0)cursor_y_drum = 0;
  if (cursor_y_drum > 7)cursor_y_drum = 7;
  if (digitalRead(button_0)) {
    seq_drum[cursor_y_drum][cursor_x_drum] = true;
  }
  if (digitalRead(button_1)) {
    seq_drum[cursor_y_drum][cursor_x_drum] = false;
  }

  seq_drum_kick   = "";
  seq_drum_snare3 = "";
  seq_drum_snare4 = "";
  seq_drum_hihat1 = "";
  seq_drum_hihat2 = "";
  seq_drum_clap1  = "";
  seq_drum_water1 = "";
  seq_drum_snap1  = "";
  for (int i = 0; i < 16; i++) {

    if (seq_drum[0][i]) {
      seq_drum_kick += "x";
    } else if (seq_drum[0][i] == 0) {
      seq_drum_kick += ".";
    }

    if (seq_drum[1][i]) {
      seq_drum_snare3 += "x";
    } else if (seq_drum[1][i] == 0) {
      seq_drum_snare3 += "_";
    }

    if (seq_drum[2][i]) {
      seq_drum_snare4 += "x";
    } else if (seq_drum[2][i] == 0) {
      seq_drum_snare4 += ".";
    }
    if (seq_drum[3][i]) {
      seq_drum_hihat1 += "x";
    } else if (seq_drum[3][i] == 0) {
      seq_drum_hihat1 += "_";
    }
    if (seq_drum[4][i]) {
      seq_drum_hihat2 += "x";
    } else if (seq_drum[4][i] == 0) {
      seq_drum_hihat2 += ".";
    }
    if (seq_drum[5][i]) {
      seq_drum_clap1 += "x";
    } else if (seq_drum[5][i] == 0) {
      seq_drum_clap1 += "_";
    }
    if (seq_drum[6][i]) {
      seq_drum_water1 += "x";
    } else if (seq_drum[6][i] == 0) {
      seq_drum_water1 += ".";
    }
    if (seq_drum[7][i]) {
      seq_drum_snap1 += "x";
    } else if (seq_drum[7][i] == 0) {
      seq_drum_snap1 += "_";
    }
  }
}

void drum_seq_disp() {
  u8g2.clearBuffer();
  set_drum_seq();

  u8g2.setFont(Disp_Font);
  u8g2.drawFrame(master_count * 8, 0, 8, 8);
  u8g2.drawFrame(master_count * 8, 8, 8, 8);
  u8g2.drawFrame(master_count * 8, 16, 8, 8);
  u8g2.drawFrame(master_count * 8, 24, 8, 8);
  u8g2.drawFrame(master_count * 8, 32, 8, 8);
  u8g2.drawFrame(master_count * 8, 40, 8, 8);
  u8g2.drawFrame(master_count * 8, 48, 8, 8);
  u8g2.drawFrame(master_count * 8, 54, 8, 8);
  //u8g2.drawFrame(master_count * 8, 63, 8, 8);

  u8g2.drawFrame(cursor_x_drum * 8, cursor_y_drum * 8, 8, 8);
  // u8g2.setCursor(master_count*5,10);
  // u8g2.print(master_count+1);

  u8g2.setCursor(0, 8);
  u8g2.print(seq_drum_kick);
  u8g2.setCursor(0, 16);
  u8g2.print(seq_drum_snare3);
  u8g2.setCursor(0, 24);
  u8g2.print(seq_drum_snare4);
  u8g2.setCursor(0, 32);
  u8g2.print(seq_drum_hihat1);
  u8g2.setCursor(0, 40);
  u8g2.print(seq_drum_hihat2);
  u8g2.setCursor(0, 48);
  u8g2.print(seq_drum_clap1);
  u8g2.setCursor(0, 56);
  u8g2.print(seq_drum_water1);
  u8g2.setCursor(0, 64);
  u8g2.print(seq_drum_snap1);
  u8g2.sendBuffer();

}

void drum_part() {
  if (seq_drum[0][master_count])  {
    kick9.start();
  }
  if (seq_drum[1][master_count])  {
    snare3.start();
  }
  if (seq_drum[2][master_count]) {
    snare4.start();
  }
  if (seq_drum[3][master_count]) {
    hihat1.start();
  }
  if (seq_drum[4][master_count]) {
    hihat2.start();
  }
  if (seq_drum[5][master_count])  {
    clap.start();
  }
  if (seq_drum[6][master_count])  {
    water1.start();
  }
  if (seq_drum[7][master_count])  {
    snap1.start();
  }
}

void melo_part() {
  if (seq_melo_trig[0][master_count]) {
    triWarm0.setFreq( mtof(seq_melo[0][master_count])  ) ;
    envB0.setADLevels((byte)180, (byte)100);                    // bassのエンベロープレベル   0~255
    envB0.setTimes(attack_time, decay_time, sustain_time, release_time);  // bassのエンベロープタイム
    envB0.noteOn();
  }
  if (seq_melo_trig[1][master_count]) {
    triWarm1.setFreq( mtof(seq_melo[1][master_count])  ) ;
    envB1.setADLevels((byte)180, (byte)100);                    // bassのエンベロープレベル   0~255
    envB1.setTimes(attack_time, decay_time, sustain_time, release_time);  // bassのエンベロープタイム
    envB1.noteOn();
  }

  if (seq_melo_trig[2][master_count]) {
    triWarm2.setFreq( mtof(seq_melo[2][master_count])  ) ;
    envB2.setADLevels((byte)180, (byte)100);                    // bassのエンベロープレベル   0~255
    envB2.setTimes(attack_time, decay_time, sustain_time, release_time);  // bassのエンベロープタイム
    envB2.noteOn();
  }

  if (seq_melo_trig[3][master_count]) {
    triWarm3.setFreq( mtof(seq_melo[3][master_count])  ) ;
    envB3.setADLevels((byte)180, (byte)100);                    // bassのエンベロープレベル   0~255
    envB3.setTimes(attack_time, decay_time, sustain_time, release_time);  // bassのエンベロープタイム
    envB3.noteOn();
  }

}

void set_melo_seq_12() {

  if (digitalRead(cross_button_up) && digitalRead(button_0) == 0)cursor_y_melo_12 += -1;
  if (digitalRead(cross_button_down) && digitalRead(button_0) == 0)cursor_y_melo_12 += 1;
  if (digitalRead(cross_button_right) && digitalRead(button_0) == 0)cursor_x_melo_12 += 1;
  if (digitalRead(cross_button_left) && digitalRead(button_0) == 0)cursor_x_melo_12 += -1;
  if (cursor_x_melo_12 < 0)cursor_x_melo_12 = 0;
  if (cursor_x_melo_12 > 7)cursor_x_melo_12 = 7;
  if (cursor_y_melo_12 < 0)cursor_y_melo_12 = 0;
  if (cursor_y_melo_12 > 3)cursor_y_melo_12 = 3;

  if (cursor_y_melo_12 < 2) {
    if (digitalRead(button_0) && digitalRead(cross_button_up)) {
      seq_melo[cursor_y_melo_12][cursor_x_melo_12] += 1;
      seq_melo[cursor_y_melo_12][cursor_x_melo_12] = constrain(seq_melo[cursor_y_melo_12][cursor_x_melo_12], 0, 128);
      seq_melo_trig[cursor_y_melo_12][cursor_x_melo_12] = true;
    }
    if (digitalRead(button_0) && digitalRead(cross_button_down)) {
      seq_melo[cursor_y_melo_12][cursor_x_melo_12] += -1;
      seq_melo[cursor_y_melo_12][cursor_x_melo_12] = constrain(seq_melo[cursor_y_melo_12][cursor_x_melo_12], 0, 128);
      seq_melo_trig[cursor_y_melo_12][cursor_x_melo_12] = true;
    }
    if (digitalRead(button_0) && digitalRead(cross_button_right)) {
      seq_melo[cursor_y_melo_12][cursor_x_melo_12] += 12;
      seq_melo[cursor_y_melo_12][cursor_x_melo_12] = constrain(seq_melo[cursor_y_melo_12][cursor_x_melo_12], 0, 128);
      seq_melo_trig[cursor_y_melo_12][cursor_x_melo_12] = true;
    }
    if (digitalRead(button_0) && digitalRead(cross_button_left)) {
      seq_melo[cursor_y_melo_12][cursor_x_melo_12] += -12;
      seq_melo[cursor_y_melo_12][cursor_x_melo_12] = constrain(seq_melo[cursor_y_melo_12][cursor_x_melo_12], 0, 128);
      seq_melo_trig[cursor_y_melo_12][cursor_x_melo_12] = true;
    }
    if (digitalRead(button_1)) {
      seq_melo_trig[cursor_y_melo_12][cursor_x_melo_12] = false;
    }
    if (digitalRead(button_0)) {
      seq_melo_trig[cursor_y_melo_12][cursor_x_melo_12] = true;
    }
  } else {
    if (digitalRead(button_0) && digitalRead(cross_button_up)) {
      seq_melo[cursor_y_melo_12 - 2][cursor_x_melo_12 + 8] += 1;
      seq_melo[cursor_y_melo_12 - 2][cursor_x_melo_12 + 8] = constrain(seq_melo[cursor_y_melo_12 - 2][cursor_x_melo_12 + 8], 0, 128);
      seq_melo_trig[cursor_y_melo_12 - 2][cursor_x_melo_12 + 8] = true;
    }
    if (digitalRead(button_0) && digitalRead(cross_button_down)) {
      seq_melo[cursor_y_melo_12 - 2][cursor_x_melo_12 + 8] += -1;
      seq_melo[cursor_y_melo_12 - 2][cursor_x_melo_12 + 8] = constrain(seq_melo[cursor_y_melo_12 - 2][cursor_x_melo_12 + 8], 0, 128);
      seq_melo_trig[cursor_y_melo_12 - 2][cursor_x_melo_12 + 8] = true;
    }
    if (digitalRead(button_0) && digitalRead(cross_button_right)) {
      seq_melo[cursor_y_melo_12 - 2][cursor_x_melo_12 + 8] += 12;
      seq_melo[cursor_y_melo_12 - 2][cursor_x_melo_12 + 8] = constrain(seq_melo[cursor_y_melo_12 - 2][cursor_x_melo_12 + 8], 0, 128);
      seq_melo_trig[cursor_y_melo_12 - 2][cursor_x_melo_12 + 8] = true;
    }

    if (digitalRead(button_0) && digitalRead(cross_button_left)) {
      seq_melo[cursor_y_melo_12 - 2][cursor_x_melo_12 + 8] += -12;
      seq_melo[cursor_y_melo_12 - 2][cursor_x_melo_12 + 8] = constrain(seq_melo[cursor_y_melo_12 - 2][cursor_x_melo_12 + 8], 0, 128);
      seq_melo_trig[cursor_y_melo_12 - 2][cursor_x_melo_12 + 8] = true;
    }

    if (digitalRead(button_1)) {
      seq_melo_trig[cursor_y_melo_12 - 2][cursor_x_melo_12 + 8] = false;
    }
    if (digitalRead(button_0)) {
      seq_melo_trig[cursor_y_melo_12 - 2][cursor_x_melo_12 + 8] = true;
    }
  }

  seq_melo_oct0_8 = "";
  seq_melo_key0_8 = "";
  seq_melo_oct1_8 = "";
  seq_melo_key1_8 = "";

  seq_melo_oct0_16 = "";
  seq_melo_key0_16 = "";
  seq_melo_oct1_16 = "";
  seq_melo_key1_16 = "";

  for (int i = 0; i < 16; i++) {

    if (i < 8) {
      if (seq_melo_trig[0][i]) {
        seq_melo_oct0_8 += oct_name[(int)seq_melo[0][i] / 12];
      } else if (seq_melo_trig[0][i] == 0) {
        seq_melo_oct0_8 += "__";
      }
      if (seq_melo_trig[0][i]) {
        seq_melo_key0_8 += note_name[(int)seq_melo[0][i] % 12];
      } else if (seq_melo_trig[0][i] == 0) {
        seq_melo_key0_8 += "__";
      }

      if (seq_melo_trig[1][i]) {
        seq_melo_oct1_8 += oct_name[(int)seq_melo[1][i] / 12];
      } else if (seq_melo_trig[1][i] == 0) {
        seq_melo_oct1_8 += "__";
      }
      if (seq_melo_trig[1][i]) {
        seq_melo_key1_8 += note_name[(int)seq_melo[1][i] % 12];
      } else if (seq_melo_trig[1][i] == 0) {
        seq_melo_key1_8 += "__";
      }
    } else {

      if (seq_melo_trig[0][i]) {
        seq_melo_oct0_16 += oct_name[(int)seq_melo[0][i] / 12];
      } else if (seq_melo_trig[0][i] == 0) {
        seq_melo_oct0_16 += "__";
      }
      if (seq_melo_trig[0][i]) {
        seq_melo_key0_16 += note_name[(int)seq_melo[0][i] % 12];
      } else if (seq_melo_trig[0][i] == 0) {
        seq_melo_key0_16 += "__";
      }

      if (seq_melo_trig[1][i]) {
        seq_melo_oct1_16 += oct_name[(int)seq_melo[1][i] / 12];
      } else if (seq_melo_trig[1][i] == 0) {
        seq_melo_oct1_16 += "__";
      }
      if (seq_melo_trig[1][i]) {
        seq_melo_key1_16 += note_name[(int)seq_melo[1][i] % 12];
      } else if (seq_melo_trig[1][i] == 0) {
        seq_melo_key1_16 += "__";
      }
    }
  } //for終わり

}//set_melo_seq()終わり

void melo_seq_disp_12() {
  u8g2.clearBuffer();
  set_melo_seq_12();
  u8g2.setFont(Disp_Font);
  if (master_count < 8) {
    u8g2.drawFrame(master_count * 16, 0, 8, 8);
    u8g2.drawFrame(master_count * 16, 7, 8, 8);
    u8g2.drawFrame(master_count * 16, 15, 8, 8);
    u8g2.drawFrame(master_count * 16, 23, 8, 8);

  }
  if (master_count >= 8) {
    u8g2.drawFrame((master_count - 8) * 16, 31, 8, 8);
    u8g2.drawFrame((master_count - 8) * 16, 39, 8, 8);
    u8g2.drawFrame((master_count - 8) * 16, 47, 8, 8);
    u8g2.drawFrame((master_count - 8) * 16, 53, 8, 8);
  }
  u8g2.drawFrame(cursor_x_melo_12 * 16, cursor_y_melo_12 * 16, 8, 8);
  // u8g2.setCursor(master_count*5,10);
  // u8g2.print(master_count+1);

  u8g2.setCursor(0, 8);
  u8g2.print(seq_melo_oct0_8);
  u8g2.setCursor(0, 16);
  u8g2.print(seq_melo_key0_8);
  u8g2.setCursor(0, 24);
  u8g2.print(seq_melo_oct1_8);
  u8g2.setCursor(0, 32);
  u8g2.print(seq_melo_key1_8);
  u8g2.setCursor(0, 40);
  u8g2.print(seq_melo_oct0_16);
  u8g2.setCursor(0, 48);
  u8g2.print(seq_melo_key0_16);
  u8g2.setCursor(0, 56);
  u8g2.print(seq_melo_oct1_16);
  u8g2.setCursor(0, 64);
  u8g2.print(seq_melo_key1_16);
  u8g2.sendBuffer();

}

void set_melo_seq_34() {

  if (digitalRead(cross_button_up) && digitalRead(button_0) == 0)cursor_y_melo_34 += -1;
  if (digitalRead(cross_button_down) && digitalRead(button_0) == 0)cursor_y_melo_34 += 1;
  if (digitalRead(cross_button_right) && digitalRead(button_0) == 0)cursor_x_melo_34 += 1;
  if (digitalRead(cross_button_left) && digitalRead(button_0) == 0)cursor_x_melo_34 += -1;
  if (cursor_x_melo_34 < 0)cursor_x_melo_34 = 0;
  if (cursor_x_melo_34 > 7)cursor_x_melo_34 = 7;
  if (cursor_y_melo_34 < 0)cursor_y_melo_34 = 0;
  if (cursor_y_melo_34 > 3)cursor_y_melo_34 = 3;

  if (cursor_y_melo_34 < 2) {
    if (digitalRead(button_0) && digitalRead(cross_button_up)) {
      seq_melo[cursor_y_melo_34 + 2][cursor_x_melo_34] += 1;
      seq_melo[cursor_y_melo_34 + 2][cursor_x_melo_34] = constrain(seq_melo[cursor_y_melo_34 + 2][cursor_x_melo_34], 0, 128);
      seq_melo_trig[cursor_y_melo_34 + 2][cursor_x_melo_34] = true;
    }
    if (digitalRead(button_0) && digitalRead(cross_button_down)) {
      seq_melo[cursor_y_melo_34 + 2][cursor_x_melo_34] += -1;
      seq_melo[cursor_y_melo_34 + 2][cursor_x_melo_34] = constrain(seq_melo[cursor_y_melo_34 + 2][cursor_x_melo_34], 0, 128);
      seq_melo_trig[cursor_y_melo_34 + 2][cursor_x_melo_34] = true;
    }
    if (digitalRead(button_0) && digitalRead(cross_button_right)) {
      seq_melo[cursor_y_melo_34 + 2][cursor_x_melo_34] += 12;
      seq_melo[cursor_y_melo_34 + 2][cursor_x_melo_34] = constrain(seq_melo[cursor_y_melo_34 + 2][cursor_x_melo_34], 0, 128);
      seq_melo_trig[cursor_y_melo_34 + 2][cursor_x_melo_34] = true;
    }
    if (digitalRead(button_0) && digitalRead(cross_button_left)) {
      seq_melo[cursor_y_melo_34 + 2][cursor_x_melo_34] += -12;
      seq_melo[cursor_y_melo_34 + 2][cursor_x_melo_34] = constrain(seq_melo[cursor_y_melo_34 + 2][cursor_x_melo_34], 0, 128);
      seq_melo_trig[cursor_y_melo_34 + 2][cursor_x_melo_34] = true;
    }
    if (digitalRead(button_1)) {
      seq_melo_trig[cursor_y_melo_34 + 2][cursor_x_melo_34] = false;
    }
    if (digitalRead(button_0)) {
      seq_melo_trig[cursor_y_melo_34 + 2][cursor_x_melo_34] = true;
    }
  } else {
    if (digitalRead(button_0) && digitalRead(cross_button_up)) {
      seq_melo[cursor_y_melo_34][cursor_x_melo_34 + 8] += 1;
      seq_melo[cursor_y_melo_34][cursor_x_melo_34 + 8] = constrain(seq_melo[cursor_y_melo_34][cursor_x_melo_34 + 8], 0, 128);
      seq_melo_trig[cursor_y_melo_34][cursor_x_melo_34 + 8] = true;
    }
    if (digitalRead(button_0) && digitalRead(cross_button_down)) {
      seq_melo[cursor_y_melo_34][cursor_x_melo_34 + 8] += -1;
      seq_melo[cursor_y_melo_34][cursor_x_melo_34 + 8] = constrain(seq_melo[cursor_y_melo_34][cursor_x_melo_34 + 8], 0, 128);
      seq_melo_trig[cursor_y_melo_34][cursor_x_melo_34 + 8] = true;
    }
    if (digitalRead(button_0) && digitalRead(cross_button_right)) {
      seq_melo[cursor_y_melo_34][cursor_x_melo_34 + 8] += 12;
      seq_melo[cursor_y_melo_34][cursor_x_melo_34 + 8] = constrain(seq_melo[cursor_y_melo_34][cursor_x_melo_34 + 8], 0, 128);
      seq_melo_trig[cursor_y_melo_34][cursor_x_melo_34 + 8] = true;
    }
    if (digitalRead(button_0) && digitalRead(cross_button_left)) {
      seq_melo[cursor_y_melo_34][cursor_x_melo_34 + 8] += -12;
      seq_melo[cursor_y_melo_34][cursor_x_melo_34 + 8] = constrain(seq_melo[cursor_y_melo_34][cursor_x_melo_34 + 8], 0, 128);
      seq_melo_trig[cursor_y_melo_34][cursor_x_melo_34 + 8] = true;
    }
    if (digitalRead(button_1)) {
      seq_melo_trig[cursor_y_melo_34][cursor_x_melo_34 + 8] = false;
    }
    if (digitalRead(button_0)) {
      seq_melo_trig[cursor_y_melo_34][cursor_x_melo_34 + 8] = true;
    }
  }

  seq_melo_oct2_8 = "";
  seq_melo_key2_8 = "";
  seq_melo_oct3_8 = "";
  seq_melo_key3_8 = "";

  seq_melo_oct2_16 = "";
  seq_melo_key2_16 = "";
  seq_melo_oct3_16 = "";
  seq_melo_key3_16 = "";

  for (int i = 0; i < 16; i++) {

    if (i < 8) {
      if (seq_melo_trig[2][i]) {
        seq_melo_oct2_8 += oct_name[(int)seq_melo[2][i] / 12];
      } else if (seq_melo_trig[2][i] == 0) {
        seq_melo_oct2_8 += "__";
      }
      if (seq_melo_trig[2][i]) {
        seq_melo_key2_8 += note_name[(int)seq_melo[2][i] % 12];
      } else if (seq_melo_trig[2][i] == 0) {
        seq_melo_key2_8 += "__";
      }

      if (seq_melo_trig[3][i]) {
        seq_melo_oct3_8 += oct_name[(int)seq_melo[3][i] / 12];
      } else if (seq_melo_trig[3][i] == 0) {
        seq_melo_oct3_8 += "__";
      }
      if (seq_melo_trig[3][i]) {
        seq_melo_key3_8 += note_name[(int)seq_melo[3][i] % 12];
      } else if (seq_melo_trig[3][i] == 0) {
        seq_melo_key3_8 += "__";
      }
    } else {

      if (seq_melo_trig[2][i]) {
        seq_melo_oct2_16 += oct_name[(int)seq_melo[2][i] / 12];
      } else if (seq_melo_trig[2][i] == 0) {
        seq_melo_oct2_16 += "__";
      }
      if (seq_melo_trig[2][i]) {
        seq_melo_key2_16 += note_name[(int)seq_melo[2][i] % 12];
      } else if (seq_melo_trig[2][i] == 0) {
        seq_melo_key2_16 += "__";
      }

      if (seq_melo_trig[3][i]) {
        seq_melo_oct3_16 += oct_name[(int)seq_melo[3][i] / 12];
      } else if (seq_melo_trig[3][i] == 0) {
        seq_melo_oct3_16 += "__";
      }
      if (seq_melo_trig[3][i]) {
        seq_melo_key3_16 += note_name[(int)seq_melo[3][i] % 12];
      } else if (seq_melo_trig[3][i] == 0) {
        seq_melo_key3_16 += "__";
      }
    }
  } //for終わり

}//set_melo_seq()終わり

void melo_seq_disp_34() {
  u8g2.clearBuffer();
  set_melo_seq_34();
  u8g2.setFont(Disp_Font);
  if (master_count < 8) {
    u8g2.drawFrame(master_count * 16, 0, 8, 8);
    u8g2.drawFrame(master_count * 16, 7, 8, 8);
    u8g2.drawFrame(master_count * 16, 15, 8, 8);
    u8g2.drawFrame(master_count * 16, 23, 8, 8);

  }
  if (master_count >= 8) {
    u8g2.drawFrame((master_count - 8) * 16, 31, 8, 8);
    u8g2.drawFrame((master_count - 8) * 16, 39, 8, 8);
    u8g2.drawFrame((master_count - 8) * 16, 47, 8, 8);
    u8g2.drawFrame((master_count - 8) * 16, 53, 8, 8);
  }
  u8g2.drawFrame(cursor_x_melo_34 * 16, cursor_y_melo_34 * 16, 8, 8);
  // u8g2.setCursor(master_count*5,10);
  // u8g2.print(master_count+1);

  u8g2.setCursor(0, 8);
  u8g2.print(seq_melo_oct2_8);
  u8g2.setCursor(0, 16);
  u8g2.print(seq_melo_key2_8);
  u8g2.setCursor(0, 24);
  u8g2.print(seq_melo_oct3_8);
  u8g2.setCursor(0, 32);
  u8g2.print(seq_melo_key3_8);
  u8g2.setCursor(0, 40);
  u8g2.print(seq_melo_oct2_16);
  u8g2.setCursor(0, 48);
  u8g2.print(seq_melo_key2_16);
  u8g2.setCursor(0, 56);
  u8g2.print(seq_melo_oct3_16);
  u8g2.setCursor(0, 64);
  u8g2.print(seq_melo_key3_16);
  u8g2.sendBuffer();

}

void set_freq() {
  snare2.setFreq( 6 * (float)snare2_SAMPLERATE / (float)snare2_NUM_CELLS );
  snare3.setFreq( 6 * (float)snare3_SAMPLERATE / (float)snare3_NUM_CELLS );
  snare4.setFreq( 6 * (float)snare4_SAMPLERATE / (float)snare4_NUM_CELLS );
  kick.setFreq( 16 * (float)KICKTABLE_SAMPLERATE / (float)KICKTABLE_NUM_CELLS );
  hihat1.setFreq( 16 * (float)HIHATTABLE_SAMPLERATE / (float)HIHATTABLE_NUM_CELLS );
  clap.setFreq( 6 * (float)clap2_SAMPLERATE / (float)clap2_NUM_CELLS );
  test2.setFreq( (float)5.1 * (float)test2_SAMPLERATE / (float)test2_NUM_CELLS );
  test3.setFreq( 3 * (float)test3_SAMPLERATE / (float)test3_NUM_CELLS );
  water1.setFreq( 5 * (float)water1_SAMPLERATE / (float)water1_NUM_CELLS );
  snap1.setFreq( (float)6 * (float)snap1_SAMPLERATE / (float)snap1_NUM_CELLS );
  kick9.setFreq( (float)6 * (float)kick9_SAMPLERATE / (float)kick9_NUM_CELLS );
  hihat2.setFreq( (float)7 * (float)chihat2_SAMPLERATE / (float)chihat2_NUM_CELLS );
}

void set_pinmode() {
  pinMode(cross_button_up, INPUT);
  pinMode(cross_button_down, INPUT);
  pinMode(cross_button_left, INPUT);
  pinMode(cross_button_right, INPUT);
  pinMode(button_0, INPUT);
  pinMode(button_1, INPUT);
  pinMode(button_2, INPUT);
  pinMode(button_3, INPUT);

  gpio_set_pull_mode(GPIO_NUM_13, GPIO_PULLDOWN_ONLY);
  gpio_set_pull_mode(GPIO_NUM_23, GPIO_PULLDOWN_ONLY);
  gpio_set_pull_mode(GPIO_NUM_19, GPIO_PULLDOWN_ONLY);
  gpio_set_pull_mode(GPIO_NUM_18, GPIO_PULLDOWN_ONLY);
  gpio_set_pull_mode(GPIO_NUM_5, GPIO_PULLDOWN_ONLY);
  gpio_set_pull_mode(GPIO_NUM_17, GPIO_PULLDOWN_ONLY);
  gpio_set_pull_mode(GPIO_NUM_16, GPIO_PULLDOWN_ONLY);
  gpio_set_pull_mode(GPIO_NUM_4, GPIO_PULLDOWN_ONLY);
}
