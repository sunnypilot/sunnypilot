#include "pose.h"

namespace {
#define DIM 18
#define EDIM 18
#define MEDIM 18
typedef void (*Hfun)(double *, double *, double *);
const static double MAHA_THRESH_4 = 7.814727903251177;
const static double MAHA_THRESH_10 = 7.814727903251177;
const static double MAHA_THRESH_13 = 7.814727903251177;
const static double MAHA_THRESH_14 = 7.814727903251177;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_5397279357325005956) {
   out_5397279357325005956[0] = delta_x[0] + nom_x[0];
   out_5397279357325005956[1] = delta_x[1] + nom_x[1];
   out_5397279357325005956[2] = delta_x[2] + nom_x[2];
   out_5397279357325005956[3] = delta_x[3] + nom_x[3];
   out_5397279357325005956[4] = delta_x[4] + nom_x[4];
   out_5397279357325005956[5] = delta_x[5] + nom_x[5];
   out_5397279357325005956[6] = delta_x[6] + nom_x[6];
   out_5397279357325005956[7] = delta_x[7] + nom_x[7];
   out_5397279357325005956[8] = delta_x[8] + nom_x[8];
   out_5397279357325005956[9] = delta_x[9] + nom_x[9];
   out_5397279357325005956[10] = delta_x[10] + nom_x[10];
   out_5397279357325005956[11] = delta_x[11] + nom_x[11];
   out_5397279357325005956[12] = delta_x[12] + nom_x[12];
   out_5397279357325005956[13] = delta_x[13] + nom_x[13];
   out_5397279357325005956[14] = delta_x[14] + nom_x[14];
   out_5397279357325005956[15] = delta_x[15] + nom_x[15];
   out_5397279357325005956[16] = delta_x[16] + nom_x[16];
   out_5397279357325005956[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_5933937720863326835) {
   out_5933937720863326835[0] = -nom_x[0] + true_x[0];
   out_5933937720863326835[1] = -nom_x[1] + true_x[1];
   out_5933937720863326835[2] = -nom_x[2] + true_x[2];
   out_5933937720863326835[3] = -nom_x[3] + true_x[3];
   out_5933937720863326835[4] = -nom_x[4] + true_x[4];
   out_5933937720863326835[5] = -nom_x[5] + true_x[5];
   out_5933937720863326835[6] = -nom_x[6] + true_x[6];
   out_5933937720863326835[7] = -nom_x[7] + true_x[7];
   out_5933937720863326835[8] = -nom_x[8] + true_x[8];
   out_5933937720863326835[9] = -nom_x[9] + true_x[9];
   out_5933937720863326835[10] = -nom_x[10] + true_x[10];
   out_5933937720863326835[11] = -nom_x[11] + true_x[11];
   out_5933937720863326835[12] = -nom_x[12] + true_x[12];
   out_5933937720863326835[13] = -nom_x[13] + true_x[13];
   out_5933937720863326835[14] = -nom_x[14] + true_x[14];
   out_5933937720863326835[15] = -nom_x[15] + true_x[15];
   out_5933937720863326835[16] = -nom_x[16] + true_x[16];
   out_5933937720863326835[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_7673743991007803357) {
   out_7673743991007803357[0] = 1.0;
   out_7673743991007803357[1] = 0.0;
   out_7673743991007803357[2] = 0.0;
   out_7673743991007803357[3] = 0.0;
   out_7673743991007803357[4] = 0.0;
   out_7673743991007803357[5] = 0.0;
   out_7673743991007803357[6] = 0.0;
   out_7673743991007803357[7] = 0.0;
   out_7673743991007803357[8] = 0.0;
   out_7673743991007803357[9] = 0.0;
   out_7673743991007803357[10] = 0.0;
   out_7673743991007803357[11] = 0.0;
   out_7673743991007803357[12] = 0.0;
   out_7673743991007803357[13] = 0.0;
   out_7673743991007803357[14] = 0.0;
   out_7673743991007803357[15] = 0.0;
   out_7673743991007803357[16] = 0.0;
   out_7673743991007803357[17] = 0.0;
   out_7673743991007803357[18] = 0.0;
   out_7673743991007803357[19] = 1.0;
   out_7673743991007803357[20] = 0.0;
   out_7673743991007803357[21] = 0.0;
   out_7673743991007803357[22] = 0.0;
   out_7673743991007803357[23] = 0.0;
   out_7673743991007803357[24] = 0.0;
   out_7673743991007803357[25] = 0.0;
   out_7673743991007803357[26] = 0.0;
   out_7673743991007803357[27] = 0.0;
   out_7673743991007803357[28] = 0.0;
   out_7673743991007803357[29] = 0.0;
   out_7673743991007803357[30] = 0.0;
   out_7673743991007803357[31] = 0.0;
   out_7673743991007803357[32] = 0.0;
   out_7673743991007803357[33] = 0.0;
   out_7673743991007803357[34] = 0.0;
   out_7673743991007803357[35] = 0.0;
   out_7673743991007803357[36] = 0.0;
   out_7673743991007803357[37] = 0.0;
   out_7673743991007803357[38] = 1.0;
   out_7673743991007803357[39] = 0.0;
   out_7673743991007803357[40] = 0.0;
   out_7673743991007803357[41] = 0.0;
   out_7673743991007803357[42] = 0.0;
   out_7673743991007803357[43] = 0.0;
   out_7673743991007803357[44] = 0.0;
   out_7673743991007803357[45] = 0.0;
   out_7673743991007803357[46] = 0.0;
   out_7673743991007803357[47] = 0.0;
   out_7673743991007803357[48] = 0.0;
   out_7673743991007803357[49] = 0.0;
   out_7673743991007803357[50] = 0.0;
   out_7673743991007803357[51] = 0.0;
   out_7673743991007803357[52] = 0.0;
   out_7673743991007803357[53] = 0.0;
   out_7673743991007803357[54] = 0.0;
   out_7673743991007803357[55] = 0.0;
   out_7673743991007803357[56] = 0.0;
   out_7673743991007803357[57] = 1.0;
   out_7673743991007803357[58] = 0.0;
   out_7673743991007803357[59] = 0.0;
   out_7673743991007803357[60] = 0.0;
   out_7673743991007803357[61] = 0.0;
   out_7673743991007803357[62] = 0.0;
   out_7673743991007803357[63] = 0.0;
   out_7673743991007803357[64] = 0.0;
   out_7673743991007803357[65] = 0.0;
   out_7673743991007803357[66] = 0.0;
   out_7673743991007803357[67] = 0.0;
   out_7673743991007803357[68] = 0.0;
   out_7673743991007803357[69] = 0.0;
   out_7673743991007803357[70] = 0.0;
   out_7673743991007803357[71] = 0.0;
   out_7673743991007803357[72] = 0.0;
   out_7673743991007803357[73] = 0.0;
   out_7673743991007803357[74] = 0.0;
   out_7673743991007803357[75] = 0.0;
   out_7673743991007803357[76] = 1.0;
   out_7673743991007803357[77] = 0.0;
   out_7673743991007803357[78] = 0.0;
   out_7673743991007803357[79] = 0.0;
   out_7673743991007803357[80] = 0.0;
   out_7673743991007803357[81] = 0.0;
   out_7673743991007803357[82] = 0.0;
   out_7673743991007803357[83] = 0.0;
   out_7673743991007803357[84] = 0.0;
   out_7673743991007803357[85] = 0.0;
   out_7673743991007803357[86] = 0.0;
   out_7673743991007803357[87] = 0.0;
   out_7673743991007803357[88] = 0.0;
   out_7673743991007803357[89] = 0.0;
   out_7673743991007803357[90] = 0.0;
   out_7673743991007803357[91] = 0.0;
   out_7673743991007803357[92] = 0.0;
   out_7673743991007803357[93] = 0.0;
   out_7673743991007803357[94] = 0.0;
   out_7673743991007803357[95] = 1.0;
   out_7673743991007803357[96] = 0.0;
   out_7673743991007803357[97] = 0.0;
   out_7673743991007803357[98] = 0.0;
   out_7673743991007803357[99] = 0.0;
   out_7673743991007803357[100] = 0.0;
   out_7673743991007803357[101] = 0.0;
   out_7673743991007803357[102] = 0.0;
   out_7673743991007803357[103] = 0.0;
   out_7673743991007803357[104] = 0.0;
   out_7673743991007803357[105] = 0.0;
   out_7673743991007803357[106] = 0.0;
   out_7673743991007803357[107] = 0.0;
   out_7673743991007803357[108] = 0.0;
   out_7673743991007803357[109] = 0.0;
   out_7673743991007803357[110] = 0.0;
   out_7673743991007803357[111] = 0.0;
   out_7673743991007803357[112] = 0.0;
   out_7673743991007803357[113] = 0.0;
   out_7673743991007803357[114] = 1.0;
   out_7673743991007803357[115] = 0.0;
   out_7673743991007803357[116] = 0.0;
   out_7673743991007803357[117] = 0.0;
   out_7673743991007803357[118] = 0.0;
   out_7673743991007803357[119] = 0.0;
   out_7673743991007803357[120] = 0.0;
   out_7673743991007803357[121] = 0.0;
   out_7673743991007803357[122] = 0.0;
   out_7673743991007803357[123] = 0.0;
   out_7673743991007803357[124] = 0.0;
   out_7673743991007803357[125] = 0.0;
   out_7673743991007803357[126] = 0.0;
   out_7673743991007803357[127] = 0.0;
   out_7673743991007803357[128] = 0.0;
   out_7673743991007803357[129] = 0.0;
   out_7673743991007803357[130] = 0.0;
   out_7673743991007803357[131] = 0.0;
   out_7673743991007803357[132] = 0.0;
   out_7673743991007803357[133] = 1.0;
   out_7673743991007803357[134] = 0.0;
   out_7673743991007803357[135] = 0.0;
   out_7673743991007803357[136] = 0.0;
   out_7673743991007803357[137] = 0.0;
   out_7673743991007803357[138] = 0.0;
   out_7673743991007803357[139] = 0.0;
   out_7673743991007803357[140] = 0.0;
   out_7673743991007803357[141] = 0.0;
   out_7673743991007803357[142] = 0.0;
   out_7673743991007803357[143] = 0.0;
   out_7673743991007803357[144] = 0.0;
   out_7673743991007803357[145] = 0.0;
   out_7673743991007803357[146] = 0.0;
   out_7673743991007803357[147] = 0.0;
   out_7673743991007803357[148] = 0.0;
   out_7673743991007803357[149] = 0.0;
   out_7673743991007803357[150] = 0.0;
   out_7673743991007803357[151] = 0.0;
   out_7673743991007803357[152] = 1.0;
   out_7673743991007803357[153] = 0.0;
   out_7673743991007803357[154] = 0.0;
   out_7673743991007803357[155] = 0.0;
   out_7673743991007803357[156] = 0.0;
   out_7673743991007803357[157] = 0.0;
   out_7673743991007803357[158] = 0.0;
   out_7673743991007803357[159] = 0.0;
   out_7673743991007803357[160] = 0.0;
   out_7673743991007803357[161] = 0.0;
   out_7673743991007803357[162] = 0.0;
   out_7673743991007803357[163] = 0.0;
   out_7673743991007803357[164] = 0.0;
   out_7673743991007803357[165] = 0.0;
   out_7673743991007803357[166] = 0.0;
   out_7673743991007803357[167] = 0.0;
   out_7673743991007803357[168] = 0.0;
   out_7673743991007803357[169] = 0.0;
   out_7673743991007803357[170] = 0.0;
   out_7673743991007803357[171] = 1.0;
   out_7673743991007803357[172] = 0.0;
   out_7673743991007803357[173] = 0.0;
   out_7673743991007803357[174] = 0.0;
   out_7673743991007803357[175] = 0.0;
   out_7673743991007803357[176] = 0.0;
   out_7673743991007803357[177] = 0.0;
   out_7673743991007803357[178] = 0.0;
   out_7673743991007803357[179] = 0.0;
   out_7673743991007803357[180] = 0.0;
   out_7673743991007803357[181] = 0.0;
   out_7673743991007803357[182] = 0.0;
   out_7673743991007803357[183] = 0.0;
   out_7673743991007803357[184] = 0.0;
   out_7673743991007803357[185] = 0.0;
   out_7673743991007803357[186] = 0.0;
   out_7673743991007803357[187] = 0.0;
   out_7673743991007803357[188] = 0.0;
   out_7673743991007803357[189] = 0.0;
   out_7673743991007803357[190] = 1.0;
   out_7673743991007803357[191] = 0.0;
   out_7673743991007803357[192] = 0.0;
   out_7673743991007803357[193] = 0.0;
   out_7673743991007803357[194] = 0.0;
   out_7673743991007803357[195] = 0.0;
   out_7673743991007803357[196] = 0.0;
   out_7673743991007803357[197] = 0.0;
   out_7673743991007803357[198] = 0.0;
   out_7673743991007803357[199] = 0.0;
   out_7673743991007803357[200] = 0.0;
   out_7673743991007803357[201] = 0.0;
   out_7673743991007803357[202] = 0.0;
   out_7673743991007803357[203] = 0.0;
   out_7673743991007803357[204] = 0.0;
   out_7673743991007803357[205] = 0.0;
   out_7673743991007803357[206] = 0.0;
   out_7673743991007803357[207] = 0.0;
   out_7673743991007803357[208] = 0.0;
   out_7673743991007803357[209] = 1.0;
   out_7673743991007803357[210] = 0.0;
   out_7673743991007803357[211] = 0.0;
   out_7673743991007803357[212] = 0.0;
   out_7673743991007803357[213] = 0.0;
   out_7673743991007803357[214] = 0.0;
   out_7673743991007803357[215] = 0.0;
   out_7673743991007803357[216] = 0.0;
   out_7673743991007803357[217] = 0.0;
   out_7673743991007803357[218] = 0.0;
   out_7673743991007803357[219] = 0.0;
   out_7673743991007803357[220] = 0.0;
   out_7673743991007803357[221] = 0.0;
   out_7673743991007803357[222] = 0.0;
   out_7673743991007803357[223] = 0.0;
   out_7673743991007803357[224] = 0.0;
   out_7673743991007803357[225] = 0.0;
   out_7673743991007803357[226] = 0.0;
   out_7673743991007803357[227] = 0.0;
   out_7673743991007803357[228] = 1.0;
   out_7673743991007803357[229] = 0.0;
   out_7673743991007803357[230] = 0.0;
   out_7673743991007803357[231] = 0.0;
   out_7673743991007803357[232] = 0.0;
   out_7673743991007803357[233] = 0.0;
   out_7673743991007803357[234] = 0.0;
   out_7673743991007803357[235] = 0.0;
   out_7673743991007803357[236] = 0.0;
   out_7673743991007803357[237] = 0.0;
   out_7673743991007803357[238] = 0.0;
   out_7673743991007803357[239] = 0.0;
   out_7673743991007803357[240] = 0.0;
   out_7673743991007803357[241] = 0.0;
   out_7673743991007803357[242] = 0.0;
   out_7673743991007803357[243] = 0.0;
   out_7673743991007803357[244] = 0.0;
   out_7673743991007803357[245] = 0.0;
   out_7673743991007803357[246] = 0.0;
   out_7673743991007803357[247] = 1.0;
   out_7673743991007803357[248] = 0.0;
   out_7673743991007803357[249] = 0.0;
   out_7673743991007803357[250] = 0.0;
   out_7673743991007803357[251] = 0.0;
   out_7673743991007803357[252] = 0.0;
   out_7673743991007803357[253] = 0.0;
   out_7673743991007803357[254] = 0.0;
   out_7673743991007803357[255] = 0.0;
   out_7673743991007803357[256] = 0.0;
   out_7673743991007803357[257] = 0.0;
   out_7673743991007803357[258] = 0.0;
   out_7673743991007803357[259] = 0.0;
   out_7673743991007803357[260] = 0.0;
   out_7673743991007803357[261] = 0.0;
   out_7673743991007803357[262] = 0.0;
   out_7673743991007803357[263] = 0.0;
   out_7673743991007803357[264] = 0.0;
   out_7673743991007803357[265] = 0.0;
   out_7673743991007803357[266] = 1.0;
   out_7673743991007803357[267] = 0.0;
   out_7673743991007803357[268] = 0.0;
   out_7673743991007803357[269] = 0.0;
   out_7673743991007803357[270] = 0.0;
   out_7673743991007803357[271] = 0.0;
   out_7673743991007803357[272] = 0.0;
   out_7673743991007803357[273] = 0.0;
   out_7673743991007803357[274] = 0.0;
   out_7673743991007803357[275] = 0.0;
   out_7673743991007803357[276] = 0.0;
   out_7673743991007803357[277] = 0.0;
   out_7673743991007803357[278] = 0.0;
   out_7673743991007803357[279] = 0.0;
   out_7673743991007803357[280] = 0.0;
   out_7673743991007803357[281] = 0.0;
   out_7673743991007803357[282] = 0.0;
   out_7673743991007803357[283] = 0.0;
   out_7673743991007803357[284] = 0.0;
   out_7673743991007803357[285] = 1.0;
   out_7673743991007803357[286] = 0.0;
   out_7673743991007803357[287] = 0.0;
   out_7673743991007803357[288] = 0.0;
   out_7673743991007803357[289] = 0.0;
   out_7673743991007803357[290] = 0.0;
   out_7673743991007803357[291] = 0.0;
   out_7673743991007803357[292] = 0.0;
   out_7673743991007803357[293] = 0.0;
   out_7673743991007803357[294] = 0.0;
   out_7673743991007803357[295] = 0.0;
   out_7673743991007803357[296] = 0.0;
   out_7673743991007803357[297] = 0.0;
   out_7673743991007803357[298] = 0.0;
   out_7673743991007803357[299] = 0.0;
   out_7673743991007803357[300] = 0.0;
   out_7673743991007803357[301] = 0.0;
   out_7673743991007803357[302] = 0.0;
   out_7673743991007803357[303] = 0.0;
   out_7673743991007803357[304] = 1.0;
   out_7673743991007803357[305] = 0.0;
   out_7673743991007803357[306] = 0.0;
   out_7673743991007803357[307] = 0.0;
   out_7673743991007803357[308] = 0.0;
   out_7673743991007803357[309] = 0.0;
   out_7673743991007803357[310] = 0.0;
   out_7673743991007803357[311] = 0.0;
   out_7673743991007803357[312] = 0.0;
   out_7673743991007803357[313] = 0.0;
   out_7673743991007803357[314] = 0.0;
   out_7673743991007803357[315] = 0.0;
   out_7673743991007803357[316] = 0.0;
   out_7673743991007803357[317] = 0.0;
   out_7673743991007803357[318] = 0.0;
   out_7673743991007803357[319] = 0.0;
   out_7673743991007803357[320] = 0.0;
   out_7673743991007803357[321] = 0.0;
   out_7673743991007803357[322] = 0.0;
   out_7673743991007803357[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_5890605046819702007) {
   out_5890605046819702007[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_5890605046819702007[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_5890605046819702007[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_5890605046819702007[3] = dt*state[12] + state[3];
   out_5890605046819702007[4] = dt*state[13] + state[4];
   out_5890605046819702007[5] = dt*state[14] + state[5];
   out_5890605046819702007[6] = state[6];
   out_5890605046819702007[7] = state[7];
   out_5890605046819702007[8] = state[8];
   out_5890605046819702007[9] = state[9];
   out_5890605046819702007[10] = state[10];
   out_5890605046819702007[11] = state[11];
   out_5890605046819702007[12] = state[12];
   out_5890605046819702007[13] = state[13];
   out_5890605046819702007[14] = state[14];
   out_5890605046819702007[15] = state[15];
   out_5890605046819702007[16] = state[16];
   out_5890605046819702007[17] = state[17];
}
void F_fun(double *state, double dt, double *out_4636317617642519286) {
   out_4636317617642519286[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4636317617642519286[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4636317617642519286[2] = 0;
   out_4636317617642519286[3] = 0;
   out_4636317617642519286[4] = 0;
   out_4636317617642519286[5] = 0;
   out_4636317617642519286[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4636317617642519286[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4636317617642519286[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4636317617642519286[9] = 0;
   out_4636317617642519286[10] = 0;
   out_4636317617642519286[11] = 0;
   out_4636317617642519286[12] = 0;
   out_4636317617642519286[13] = 0;
   out_4636317617642519286[14] = 0;
   out_4636317617642519286[15] = 0;
   out_4636317617642519286[16] = 0;
   out_4636317617642519286[17] = 0;
   out_4636317617642519286[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4636317617642519286[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4636317617642519286[20] = 0;
   out_4636317617642519286[21] = 0;
   out_4636317617642519286[22] = 0;
   out_4636317617642519286[23] = 0;
   out_4636317617642519286[24] = 0;
   out_4636317617642519286[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4636317617642519286[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4636317617642519286[27] = 0;
   out_4636317617642519286[28] = 0;
   out_4636317617642519286[29] = 0;
   out_4636317617642519286[30] = 0;
   out_4636317617642519286[31] = 0;
   out_4636317617642519286[32] = 0;
   out_4636317617642519286[33] = 0;
   out_4636317617642519286[34] = 0;
   out_4636317617642519286[35] = 0;
   out_4636317617642519286[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4636317617642519286[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4636317617642519286[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4636317617642519286[39] = 0;
   out_4636317617642519286[40] = 0;
   out_4636317617642519286[41] = 0;
   out_4636317617642519286[42] = 0;
   out_4636317617642519286[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4636317617642519286[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4636317617642519286[45] = 0;
   out_4636317617642519286[46] = 0;
   out_4636317617642519286[47] = 0;
   out_4636317617642519286[48] = 0;
   out_4636317617642519286[49] = 0;
   out_4636317617642519286[50] = 0;
   out_4636317617642519286[51] = 0;
   out_4636317617642519286[52] = 0;
   out_4636317617642519286[53] = 0;
   out_4636317617642519286[54] = 0;
   out_4636317617642519286[55] = 0;
   out_4636317617642519286[56] = 0;
   out_4636317617642519286[57] = 1;
   out_4636317617642519286[58] = 0;
   out_4636317617642519286[59] = 0;
   out_4636317617642519286[60] = 0;
   out_4636317617642519286[61] = 0;
   out_4636317617642519286[62] = 0;
   out_4636317617642519286[63] = 0;
   out_4636317617642519286[64] = 0;
   out_4636317617642519286[65] = 0;
   out_4636317617642519286[66] = dt;
   out_4636317617642519286[67] = 0;
   out_4636317617642519286[68] = 0;
   out_4636317617642519286[69] = 0;
   out_4636317617642519286[70] = 0;
   out_4636317617642519286[71] = 0;
   out_4636317617642519286[72] = 0;
   out_4636317617642519286[73] = 0;
   out_4636317617642519286[74] = 0;
   out_4636317617642519286[75] = 0;
   out_4636317617642519286[76] = 1;
   out_4636317617642519286[77] = 0;
   out_4636317617642519286[78] = 0;
   out_4636317617642519286[79] = 0;
   out_4636317617642519286[80] = 0;
   out_4636317617642519286[81] = 0;
   out_4636317617642519286[82] = 0;
   out_4636317617642519286[83] = 0;
   out_4636317617642519286[84] = 0;
   out_4636317617642519286[85] = dt;
   out_4636317617642519286[86] = 0;
   out_4636317617642519286[87] = 0;
   out_4636317617642519286[88] = 0;
   out_4636317617642519286[89] = 0;
   out_4636317617642519286[90] = 0;
   out_4636317617642519286[91] = 0;
   out_4636317617642519286[92] = 0;
   out_4636317617642519286[93] = 0;
   out_4636317617642519286[94] = 0;
   out_4636317617642519286[95] = 1;
   out_4636317617642519286[96] = 0;
   out_4636317617642519286[97] = 0;
   out_4636317617642519286[98] = 0;
   out_4636317617642519286[99] = 0;
   out_4636317617642519286[100] = 0;
   out_4636317617642519286[101] = 0;
   out_4636317617642519286[102] = 0;
   out_4636317617642519286[103] = 0;
   out_4636317617642519286[104] = dt;
   out_4636317617642519286[105] = 0;
   out_4636317617642519286[106] = 0;
   out_4636317617642519286[107] = 0;
   out_4636317617642519286[108] = 0;
   out_4636317617642519286[109] = 0;
   out_4636317617642519286[110] = 0;
   out_4636317617642519286[111] = 0;
   out_4636317617642519286[112] = 0;
   out_4636317617642519286[113] = 0;
   out_4636317617642519286[114] = 1;
   out_4636317617642519286[115] = 0;
   out_4636317617642519286[116] = 0;
   out_4636317617642519286[117] = 0;
   out_4636317617642519286[118] = 0;
   out_4636317617642519286[119] = 0;
   out_4636317617642519286[120] = 0;
   out_4636317617642519286[121] = 0;
   out_4636317617642519286[122] = 0;
   out_4636317617642519286[123] = 0;
   out_4636317617642519286[124] = 0;
   out_4636317617642519286[125] = 0;
   out_4636317617642519286[126] = 0;
   out_4636317617642519286[127] = 0;
   out_4636317617642519286[128] = 0;
   out_4636317617642519286[129] = 0;
   out_4636317617642519286[130] = 0;
   out_4636317617642519286[131] = 0;
   out_4636317617642519286[132] = 0;
   out_4636317617642519286[133] = 1;
   out_4636317617642519286[134] = 0;
   out_4636317617642519286[135] = 0;
   out_4636317617642519286[136] = 0;
   out_4636317617642519286[137] = 0;
   out_4636317617642519286[138] = 0;
   out_4636317617642519286[139] = 0;
   out_4636317617642519286[140] = 0;
   out_4636317617642519286[141] = 0;
   out_4636317617642519286[142] = 0;
   out_4636317617642519286[143] = 0;
   out_4636317617642519286[144] = 0;
   out_4636317617642519286[145] = 0;
   out_4636317617642519286[146] = 0;
   out_4636317617642519286[147] = 0;
   out_4636317617642519286[148] = 0;
   out_4636317617642519286[149] = 0;
   out_4636317617642519286[150] = 0;
   out_4636317617642519286[151] = 0;
   out_4636317617642519286[152] = 1;
   out_4636317617642519286[153] = 0;
   out_4636317617642519286[154] = 0;
   out_4636317617642519286[155] = 0;
   out_4636317617642519286[156] = 0;
   out_4636317617642519286[157] = 0;
   out_4636317617642519286[158] = 0;
   out_4636317617642519286[159] = 0;
   out_4636317617642519286[160] = 0;
   out_4636317617642519286[161] = 0;
   out_4636317617642519286[162] = 0;
   out_4636317617642519286[163] = 0;
   out_4636317617642519286[164] = 0;
   out_4636317617642519286[165] = 0;
   out_4636317617642519286[166] = 0;
   out_4636317617642519286[167] = 0;
   out_4636317617642519286[168] = 0;
   out_4636317617642519286[169] = 0;
   out_4636317617642519286[170] = 0;
   out_4636317617642519286[171] = 1;
   out_4636317617642519286[172] = 0;
   out_4636317617642519286[173] = 0;
   out_4636317617642519286[174] = 0;
   out_4636317617642519286[175] = 0;
   out_4636317617642519286[176] = 0;
   out_4636317617642519286[177] = 0;
   out_4636317617642519286[178] = 0;
   out_4636317617642519286[179] = 0;
   out_4636317617642519286[180] = 0;
   out_4636317617642519286[181] = 0;
   out_4636317617642519286[182] = 0;
   out_4636317617642519286[183] = 0;
   out_4636317617642519286[184] = 0;
   out_4636317617642519286[185] = 0;
   out_4636317617642519286[186] = 0;
   out_4636317617642519286[187] = 0;
   out_4636317617642519286[188] = 0;
   out_4636317617642519286[189] = 0;
   out_4636317617642519286[190] = 1;
   out_4636317617642519286[191] = 0;
   out_4636317617642519286[192] = 0;
   out_4636317617642519286[193] = 0;
   out_4636317617642519286[194] = 0;
   out_4636317617642519286[195] = 0;
   out_4636317617642519286[196] = 0;
   out_4636317617642519286[197] = 0;
   out_4636317617642519286[198] = 0;
   out_4636317617642519286[199] = 0;
   out_4636317617642519286[200] = 0;
   out_4636317617642519286[201] = 0;
   out_4636317617642519286[202] = 0;
   out_4636317617642519286[203] = 0;
   out_4636317617642519286[204] = 0;
   out_4636317617642519286[205] = 0;
   out_4636317617642519286[206] = 0;
   out_4636317617642519286[207] = 0;
   out_4636317617642519286[208] = 0;
   out_4636317617642519286[209] = 1;
   out_4636317617642519286[210] = 0;
   out_4636317617642519286[211] = 0;
   out_4636317617642519286[212] = 0;
   out_4636317617642519286[213] = 0;
   out_4636317617642519286[214] = 0;
   out_4636317617642519286[215] = 0;
   out_4636317617642519286[216] = 0;
   out_4636317617642519286[217] = 0;
   out_4636317617642519286[218] = 0;
   out_4636317617642519286[219] = 0;
   out_4636317617642519286[220] = 0;
   out_4636317617642519286[221] = 0;
   out_4636317617642519286[222] = 0;
   out_4636317617642519286[223] = 0;
   out_4636317617642519286[224] = 0;
   out_4636317617642519286[225] = 0;
   out_4636317617642519286[226] = 0;
   out_4636317617642519286[227] = 0;
   out_4636317617642519286[228] = 1;
   out_4636317617642519286[229] = 0;
   out_4636317617642519286[230] = 0;
   out_4636317617642519286[231] = 0;
   out_4636317617642519286[232] = 0;
   out_4636317617642519286[233] = 0;
   out_4636317617642519286[234] = 0;
   out_4636317617642519286[235] = 0;
   out_4636317617642519286[236] = 0;
   out_4636317617642519286[237] = 0;
   out_4636317617642519286[238] = 0;
   out_4636317617642519286[239] = 0;
   out_4636317617642519286[240] = 0;
   out_4636317617642519286[241] = 0;
   out_4636317617642519286[242] = 0;
   out_4636317617642519286[243] = 0;
   out_4636317617642519286[244] = 0;
   out_4636317617642519286[245] = 0;
   out_4636317617642519286[246] = 0;
   out_4636317617642519286[247] = 1;
   out_4636317617642519286[248] = 0;
   out_4636317617642519286[249] = 0;
   out_4636317617642519286[250] = 0;
   out_4636317617642519286[251] = 0;
   out_4636317617642519286[252] = 0;
   out_4636317617642519286[253] = 0;
   out_4636317617642519286[254] = 0;
   out_4636317617642519286[255] = 0;
   out_4636317617642519286[256] = 0;
   out_4636317617642519286[257] = 0;
   out_4636317617642519286[258] = 0;
   out_4636317617642519286[259] = 0;
   out_4636317617642519286[260] = 0;
   out_4636317617642519286[261] = 0;
   out_4636317617642519286[262] = 0;
   out_4636317617642519286[263] = 0;
   out_4636317617642519286[264] = 0;
   out_4636317617642519286[265] = 0;
   out_4636317617642519286[266] = 1;
   out_4636317617642519286[267] = 0;
   out_4636317617642519286[268] = 0;
   out_4636317617642519286[269] = 0;
   out_4636317617642519286[270] = 0;
   out_4636317617642519286[271] = 0;
   out_4636317617642519286[272] = 0;
   out_4636317617642519286[273] = 0;
   out_4636317617642519286[274] = 0;
   out_4636317617642519286[275] = 0;
   out_4636317617642519286[276] = 0;
   out_4636317617642519286[277] = 0;
   out_4636317617642519286[278] = 0;
   out_4636317617642519286[279] = 0;
   out_4636317617642519286[280] = 0;
   out_4636317617642519286[281] = 0;
   out_4636317617642519286[282] = 0;
   out_4636317617642519286[283] = 0;
   out_4636317617642519286[284] = 0;
   out_4636317617642519286[285] = 1;
   out_4636317617642519286[286] = 0;
   out_4636317617642519286[287] = 0;
   out_4636317617642519286[288] = 0;
   out_4636317617642519286[289] = 0;
   out_4636317617642519286[290] = 0;
   out_4636317617642519286[291] = 0;
   out_4636317617642519286[292] = 0;
   out_4636317617642519286[293] = 0;
   out_4636317617642519286[294] = 0;
   out_4636317617642519286[295] = 0;
   out_4636317617642519286[296] = 0;
   out_4636317617642519286[297] = 0;
   out_4636317617642519286[298] = 0;
   out_4636317617642519286[299] = 0;
   out_4636317617642519286[300] = 0;
   out_4636317617642519286[301] = 0;
   out_4636317617642519286[302] = 0;
   out_4636317617642519286[303] = 0;
   out_4636317617642519286[304] = 1;
   out_4636317617642519286[305] = 0;
   out_4636317617642519286[306] = 0;
   out_4636317617642519286[307] = 0;
   out_4636317617642519286[308] = 0;
   out_4636317617642519286[309] = 0;
   out_4636317617642519286[310] = 0;
   out_4636317617642519286[311] = 0;
   out_4636317617642519286[312] = 0;
   out_4636317617642519286[313] = 0;
   out_4636317617642519286[314] = 0;
   out_4636317617642519286[315] = 0;
   out_4636317617642519286[316] = 0;
   out_4636317617642519286[317] = 0;
   out_4636317617642519286[318] = 0;
   out_4636317617642519286[319] = 0;
   out_4636317617642519286[320] = 0;
   out_4636317617642519286[321] = 0;
   out_4636317617642519286[322] = 0;
   out_4636317617642519286[323] = 1;
}
void h_4(double *state, double *unused, double *out_6675389667235001526) {
   out_6675389667235001526[0] = state[6] + state[9];
   out_6675389667235001526[1] = state[7] + state[10];
   out_6675389667235001526[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_1825662184255844636) {
   out_1825662184255844636[0] = 0;
   out_1825662184255844636[1] = 0;
   out_1825662184255844636[2] = 0;
   out_1825662184255844636[3] = 0;
   out_1825662184255844636[4] = 0;
   out_1825662184255844636[5] = 0;
   out_1825662184255844636[6] = 1;
   out_1825662184255844636[7] = 0;
   out_1825662184255844636[8] = 0;
   out_1825662184255844636[9] = 1;
   out_1825662184255844636[10] = 0;
   out_1825662184255844636[11] = 0;
   out_1825662184255844636[12] = 0;
   out_1825662184255844636[13] = 0;
   out_1825662184255844636[14] = 0;
   out_1825662184255844636[15] = 0;
   out_1825662184255844636[16] = 0;
   out_1825662184255844636[17] = 0;
   out_1825662184255844636[18] = 0;
   out_1825662184255844636[19] = 0;
   out_1825662184255844636[20] = 0;
   out_1825662184255844636[21] = 0;
   out_1825662184255844636[22] = 0;
   out_1825662184255844636[23] = 0;
   out_1825662184255844636[24] = 0;
   out_1825662184255844636[25] = 1;
   out_1825662184255844636[26] = 0;
   out_1825662184255844636[27] = 0;
   out_1825662184255844636[28] = 1;
   out_1825662184255844636[29] = 0;
   out_1825662184255844636[30] = 0;
   out_1825662184255844636[31] = 0;
   out_1825662184255844636[32] = 0;
   out_1825662184255844636[33] = 0;
   out_1825662184255844636[34] = 0;
   out_1825662184255844636[35] = 0;
   out_1825662184255844636[36] = 0;
   out_1825662184255844636[37] = 0;
   out_1825662184255844636[38] = 0;
   out_1825662184255844636[39] = 0;
   out_1825662184255844636[40] = 0;
   out_1825662184255844636[41] = 0;
   out_1825662184255844636[42] = 0;
   out_1825662184255844636[43] = 0;
   out_1825662184255844636[44] = 1;
   out_1825662184255844636[45] = 0;
   out_1825662184255844636[46] = 0;
   out_1825662184255844636[47] = 1;
   out_1825662184255844636[48] = 0;
   out_1825662184255844636[49] = 0;
   out_1825662184255844636[50] = 0;
   out_1825662184255844636[51] = 0;
   out_1825662184255844636[52] = 0;
   out_1825662184255844636[53] = 0;
}
void h_10(double *state, double *unused, double *out_7304475285605079835) {
   out_7304475285605079835[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_7304475285605079835[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_7304475285605079835[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_7360325210842106364) {
   out_7360325210842106364[0] = 0;
   out_7360325210842106364[1] = 9.8100000000000005*cos(state[1]);
   out_7360325210842106364[2] = 0;
   out_7360325210842106364[3] = 0;
   out_7360325210842106364[4] = -state[8];
   out_7360325210842106364[5] = state[7];
   out_7360325210842106364[6] = 0;
   out_7360325210842106364[7] = state[5];
   out_7360325210842106364[8] = -state[4];
   out_7360325210842106364[9] = 0;
   out_7360325210842106364[10] = 0;
   out_7360325210842106364[11] = 0;
   out_7360325210842106364[12] = 1;
   out_7360325210842106364[13] = 0;
   out_7360325210842106364[14] = 0;
   out_7360325210842106364[15] = 1;
   out_7360325210842106364[16] = 0;
   out_7360325210842106364[17] = 0;
   out_7360325210842106364[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_7360325210842106364[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_7360325210842106364[20] = 0;
   out_7360325210842106364[21] = state[8];
   out_7360325210842106364[22] = 0;
   out_7360325210842106364[23] = -state[6];
   out_7360325210842106364[24] = -state[5];
   out_7360325210842106364[25] = 0;
   out_7360325210842106364[26] = state[3];
   out_7360325210842106364[27] = 0;
   out_7360325210842106364[28] = 0;
   out_7360325210842106364[29] = 0;
   out_7360325210842106364[30] = 0;
   out_7360325210842106364[31] = 1;
   out_7360325210842106364[32] = 0;
   out_7360325210842106364[33] = 0;
   out_7360325210842106364[34] = 1;
   out_7360325210842106364[35] = 0;
   out_7360325210842106364[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_7360325210842106364[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_7360325210842106364[38] = 0;
   out_7360325210842106364[39] = -state[7];
   out_7360325210842106364[40] = state[6];
   out_7360325210842106364[41] = 0;
   out_7360325210842106364[42] = state[4];
   out_7360325210842106364[43] = -state[3];
   out_7360325210842106364[44] = 0;
   out_7360325210842106364[45] = 0;
   out_7360325210842106364[46] = 0;
   out_7360325210842106364[47] = 0;
   out_7360325210842106364[48] = 0;
   out_7360325210842106364[49] = 0;
   out_7360325210842106364[50] = 1;
   out_7360325210842106364[51] = 0;
   out_7360325210842106364[52] = 0;
   out_7360325210842106364[53] = 1;
}
void h_13(double *state, double *unused, double *out_8080300692419488060) {
   out_8080300692419488060[0] = state[3];
   out_8080300692419488060[1] = state[4];
   out_8080300692419488060[2] = state[5];
}
void H_13(double *state, double *unused, double *out_5037936009588177437) {
   out_5037936009588177437[0] = 0;
   out_5037936009588177437[1] = 0;
   out_5037936009588177437[2] = 0;
   out_5037936009588177437[3] = 1;
   out_5037936009588177437[4] = 0;
   out_5037936009588177437[5] = 0;
   out_5037936009588177437[6] = 0;
   out_5037936009588177437[7] = 0;
   out_5037936009588177437[8] = 0;
   out_5037936009588177437[9] = 0;
   out_5037936009588177437[10] = 0;
   out_5037936009588177437[11] = 0;
   out_5037936009588177437[12] = 0;
   out_5037936009588177437[13] = 0;
   out_5037936009588177437[14] = 0;
   out_5037936009588177437[15] = 0;
   out_5037936009588177437[16] = 0;
   out_5037936009588177437[17] = 0;
   out_5037936009588177437[18] = 0;
   out_5037936009588177437[19] = 0;
   out_5037936009588177437[20] = 0;
   out_5037936009588177437[21] = 0;
   out_5037936009588177437[22] = 1;
   out_5037936009588177437[23] = 0;
   out_5037936009588177437[24] = 0;
   out_5037936009588177437[25] = 0;
   out_5037936009588177437[26] = 0;
   out_5037936009588177437[27] = 0;
   out_5037936009588177437[28] = 0;
   out_5037936009588177437[29] = 0;
   out_5037936009588177437[30] = 0;
   out_5037936009588177437[31] = 0;
   out_5037936009588177437[32] = 0;
   out_5037936009588177437[33] = 0;
   out_5037936009588177437[34] = 0;
   out_5037936009588177437[35] = 0;
   out_5037936009588177437[36] = 0;
   out_5037936009588177437[37] = 0;
   out_5037936009588177437[38] = 0;
   out_5037936009588177437[39] = 0;
   out_5037936009588177437[40] = 0;
   out_5037936009588177437[41] = 1;
   out_5037936009588177437[42] = 0;
   out_5037936009588177437[43] = 0;
   out_5037936009588177437[44] = 0;
   out_5037936009588177437[45] = 0;
   out_5037936009588177437[46] = 0;
   out_5037936009588177437[47] = 0;
   out_5037936009588177437[48] = 0;
   out_5037936009588177437[49] = 0;
   out_5037936009588177437[50] = 0;
   out_5037936009588177437[51] = 0;
   out_5037936009588177437[52] = 0;
   out_5037936009588177437[53] = 0;
}
void h_14(double *state, double *unused, double *out_7316570835880231109) {
   out_7316570835880231109[0] = state[6];
   out_7316570835880231109[1] = state[7];
   out_7316570835880231109[2] = state[8];
}
void H_14(double *state, double *unused, double *out_5788903040595329165) {
   out_5788903040595329165[0] = 0;
   out_5788903040595329165[1] = 0;
   out_5788903040595329165[2] = 0;
   out_5788903040595329165[3] = 0;
   out_5788903040595329165[4] = 0;
   out_5788903040595329165[5] = 0;
   out_5788903040595329165[6] = 1;
   out_5788903040595329165[7] = 0;
   out_5788903040595329165[8] = 0;
   out_5788903040595329165[9] = 0;
   out_5788903040595329165[10] = 0;
   out_5788903040595329165[11] = 0;
   out_5788903040595329165[12] = 0;
   out_5788903040595329165[13] = 0;
   out_5788903040595329165[14] = 0;
   out_5788903040595329165[15] = 0;
   out_5788903040595329165[16] = 0;
   out_5788903040595329165[17] = 0;
   out_5788903040595329165[18] = 0;
   out_5788903040595329165[19] = 0;
   out_5788903040595329165[20] = 0;
   out_5788903040595329165[21] = 0;
   out_5788903040595329165[22] = 0;
   out_5788903040595329165[23] = 0;
   out_5788903040595329165[24] = 0;
   out_5788903040595329165[25] = 1;
   out_5788903040595329165[26] = 0;
   out_5788903040595329165[27] = 0;
   out_5788903040595329165[28] = 0;
   out_5788903040595329165[29] = 0;
   out_5788903040595329165[30] = 0;
   out_5788903040595329165[31] = 0;
   out_5788903040595329165[32] = 0;
   out_5788903040595329165[33] = 0;
   out_5788903040595329165[34] = 0;
   out_5788903040595329165[35] = 0;
   out_5788903040595329165[36] = 0;
   out_5788903040595329165[37] = 0;
   out_5788903040595329165[38] = 0;
   out_5788903040595329165[39] = 0;
   out_5788903040595329165[40] = 0;
   out_5788903040595329165[41] = 0;
   out_5788903040595329165[42] = 0;
   out_5788903040595329165[43] = 0;
   out_5788903040595329165[44] = 1;
   out_5788903040595329165[45] = 0;
   out_5788903040595329165[46] = 0;
   out_5788903040595329165[47] = 0;
   out_5788903040595329165[48] = 0;
   out_5788903040595329165[49] = 0;
   out_5788903040595329165[50] = 0;
   out_5788903040595329165[51] = 0;
   out_5788903040595329165[52] = 0;
   out_5788903040595329165[53] = 0;
}
#include <eigen3/Eigen/Dense>
#include <iostream>

typedef Eigen::Matrix<double, DIM, DIM, Eigen::RowMajor> DDM;
typedef Eigen::Matrix<double, EDIM, EDIM, Eigen::RowMajor> EEM;
typedef Eigen::Matrix<double, DIM, EDIM, Eigen::RowMajor> DEM;

void predict(double *in_x, double *in_P, double *in_Q, double dt) {
  typedef Eigen::Matrix<double, MEDIM, MEDIM, Eigen::RowMajor> RRM;

  double nx[DIM] = {0};
  double in_F[EDIM*EDIM] = {0};

  // functions from sympy
  f_fun(in_x, dt, nx);
  F_fun(in_x, dt, in_F);


  EEM F(in_F);
  EEM P(in_P);
  EEM Q(in_Q);

  RRM F_main = F.topLeftCorner(MEDIM, MEDIM);
  P.topLeftCorner(MEDIM, MEDIM) = (F_main * P.topLeftCorner(MEDIM, MEDIM)) * F_main.transpose();
  P.topRightCorner(MEDIM, EDIM - MEDIM) = F_main * P.topRightCorner(MEDIM, EDIM - MEDIM);
  P.bottomLeftCorner(EDIM - MEDIM, MEDIM) = P.bottomLeftCorner(EDIM - MEDIM, MEDIM) * F_main.transpose();

  P = P + dt*Q;

  // copy out state
  memcpy(in_x, nx, DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
}

// note: extra_args dim only correct when null space projecting
// otherwise 1
template <int ZDIM, int EADIM, bool MAHA_TEST>
void update(double *in_x, double *in_P, Hfun h_fun, Hfun H_fun, Hfun Hea_fun, double *in_z, double *in_R, double *in_ea, double MAHA_THRESHOLD) {
  typedef Eigen::Matrix<double, ZDIM, ZDIM, Eigen::RowMajor> ZZM;
  typedef Eigen::Matrix<double, ZDIM, DIM, Eigen::RowMajor> ZDM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, EDIM, Eigen::RowMajor> XEM;
  //typedef Eigen::Matrix<double, EDIM, ZDIM, Eigen::RowMajor> EZM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, 1> X1M;
  typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor> XXM;

  double in_hx[ZDIM] = {0};
  double in_H[ZDIM * DIM] = {0};
  double in_H_mod[EDIM * DIM] = {0};
  double delta_x[EDIM] = {0};
  double x_new[DIM] = {0};


  // state x, P
  Eigen::Matrix<double, ZDIM, 1> z(in_z);
  EEM P(in_P);
  ZZM pre_R(in_R);

  // functions from sympy
  h_fun(in_x, in_ea, in_hx);
  H_fun(in_x, in_ea, in_H);
  ZDM pre_H(in_H);

  // get y (y = z - hx)
  Eigen::Matrix<double, ZDIM, 1> pre_y(in_hx); pre_y = z - pre_y;
  X1M y; XXM H; XXM R;
  if (Hea_fun){
    typedef Eigen::Matrix<double, ZDIM, EADIM, Eigen::RowMajor> ZAM;
    double in_Hea[ZDIM * EADIM] = {0};
    Hea_fun(in_x, in_ea, in_Hea);
    ZAM Hea(in_Hea);
    XXM A = Hea.transpose().fullPivLu().kernel();


    y = A.transpose() * pre_y;
    H = A.transpose() * pre_H;
    R = A.transpose() * pre_R * A;
  } else {
    y = pre_y;
    H = pre_H;
    R = pre_R;
  }
  // get modified H
  H_mod_fun(in_x, in_H_mod);
  DEM H_mod(in_H_mod);
  XEM H_err = H * H_mod;

  // Do mahalobis distance test
  if (MAHA_TEST){
    XXM a = (H_err * P * H_err.transpose() + R).inverse();
    double maha_dist = y.transpose() * a * y;
    if (maha_dist > MAHA_THRESHOLD){
      R = 1.0e16 * R;
    }
  }

  // Outlier resilient weighting
  double weight = 1;//(1.5)/(1 + y.squaredNorm()/R.sum());

  // kalman gains and I_KH
  XXM S = ((H_err * P) * H_err.transpose()) + R/weight;
  XEM KT = S.fullPivLu().solve(H_err * P.transpose());
  //EZM K = KT.transpose(); TODO: WHY DOES THIS NOT COMPILE?
  //EZM K = S.fullPivLu().solve(H_err * P.transpose()).transpose();
  //std::cout << "Here is the matrix rot:\n" << K << std::endl;
  EEM I_KH = Eigen::Matrix<double, EDIM, EDIM>::Identity() - (KT.transpose() * H_err);

  // update state by injecting dx
  Eigen::Matrix<double, EDIM, 1> dx(delta_x);
  dx  = (KT.transpose() * y);
  memcpy(delta_x, dx.data(), EDIM * sizeof(double));
  err_fun(in_x, delta_x, x_new);
  Eigen::Matrix<double, DIM, 1> x(x_new);

  // update cov
  P = ((I_KH * P) * I_KH.transpose()) + ((KT.transpose() * R) * KT);

  // copy out state
  memcpy(in_x, x.data(), DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
  memcpy(in_z, y.data(), y.rows() * sizeof(double));
}




}
extern "C" {

void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_4, H_4, NULL, in_z, in_R, in_ea, MAHA_THRESH_4);
}
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_10, H_10, NULL, in_z, in_R, in_ea, MAHA_THRESH_10);
}
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_13, H_13, NULL, in_z, in_R, in_ea, MAHA_THRESH_13);
}
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_14, H_14, NULL, in_z, in_R, in_ea, MAHA_THRESH_14);
}
void pose_err_fun(double *nom_x, double *delta_x, double *out_5397279357325005956) {
  err_fun(nom_x, delta_x, out_5397279357325005956);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5933937720863326835) {
  inv_err_fun(nom_x, true_x, out_5933937720863326835);
}
void pose_H_mod_fun(double *state, double *out_7673743991007803357) {
  H_mod_fun(state, out_7673743991007803357);
}
void pose_f_fun(double *state, double dt, double *out_5890605046819702007) {
  f_fun(state,  dt, out_5890605046819702007);
}
void pose_F_fun(double *state, double dt, double *out_4636317617642519286) {
  F_fun(state,  dt, out_4636317617642519286);
}
void pose_h_4(double *state, double *unused, double *out_6675389667235001526) {
  h_4(state, unused, out_6675389667235001526);
}
void pose_H_4(double *state, double *unused, double *out_1825662184255844636) {
  H_4(state, unused, out_1825662184255844636);
}
void pose_h_10(double *state, double *unused, double *out_7304475285605079835) {
  h_10(state, unused, out_7304475285605079835);
}
void pose_H_10(double *state, double *unused, double *out_7360325210842106364) {
  H_10(state, unused, out_7360325210842106364);
}
void pose_h_13(double *state, double *unused, double *out_8080300692419488060) {
  h_13(state, unused, out_8080300692419488060);
}
void pose_H_13(double *state, double *unused, double *out_5037936009588177437) {
  H_13(state, unused, out_5037936009588177437);
}
void pose_h_14(double *state, double *unused, double *out_7316570835880231109) {
  h_14(state, unused, out_7316570835880231109);
}
void pose_H_14(double *state, double *unused, double *out_5788903040595329165) {
  H_14(state, unused, out_5788903040595329165);
}
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
}

const EKF pose = {
  .name = "pose",
  .kinds = { 4, 10, 13, 14 },
  .feature_kinds = {  },
  .f_fun = pose_f_fun,
  .F_fun = pose_F_fun,
  .err_fun = pose_err_fun,
  .inv_err_fun = pose_inv_err_fun,
  .H_mod_fun = pose_H_mod_fun,
  .predict = pose_predict,
  .hs = {
    { 4, pose_h_4 },
    { 10, pose_h_10 },
    { 13, pose_h_13 },
    { 14, pose_h_14 },
  },
  .Hs = {
    { 4, pose_H_4 },
    { 10, pose_H_10 },
    { 13, pose_H_13 },
    { 14, pose_H_14 },
  },
  .updates = {
    { 4, pose_update_4 },
    { 10, pose_update_10 },
    { 13, pose_update_13 },
    { 14, pose_update_14 },
  },
  .Hes = {
  },
  .sets = {
  },
  .extra_routines = {
  },
};

ekf_lib_init(pose)
