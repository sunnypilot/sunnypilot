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
void err_fun(double *nom_x, double *delta_x, double *out_3567706058437479740) {
   out_3567706058437479740[0] = delta_x[0] + nom_x[0];
   out_3567706058437479740[1] = delta_x[1] + nom_x[1];
   out_3567706058437479740[2] = delta_x[2] + nom_x[2];
   out_3567706058437479740[3] = delta_x[3] + nom_x[3];
   out_3567706058437479740[4] = delta_x[4] + nom_x[4];
   out_3567706058437479740[5] = delta_x[5] + nom_x[5];
   out_3567706058437479740[6] = delta_x[6] + nom_x[6];
   out_3567706058437479740[7] = delta_x[7] + nom_x[7];
   out_3567706058437479740[8] = delta_x[8] + nom_x[8];
   out_3567706058437479740[9] = delta_x[9] + nom_x[9];
   out_3567706058437479740[10] = delta_x[10] + nom_x[10];
   out_3567706058437479740[11] = delta_x[11] + nom_x[11];
   out_3567706058437479740[12] = delta_x[12] + nom_x[12];
   out_3567706058437479740[13] = delta_x[13] + nom_x[13];
   out_3567706058437479740[14] = delta_x[14] + nom_x[14];
   out_3567706058437479740[15] = delta_x[15] + nom_x[15];
   out_3567706058437479740[16] = delta_x[16] + nom_x[16];
   out_3567706058437479740[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_5596409222382176605) {
   out_5596409222382176605[0] = -nom_x[0] + true_x[0];
   out_5596409222382176605[1] = -nom_x[1] + true_x[1];
   out_5596409222382176605[2] = -nom_x[2] + true_x[2];
   out_5596409222382176605[3] = -nom_x[3] + true_x[3];
   out_5596409222382176605[4] = -nom_x[4] + true_x[4];
   out_5596409222382176605[5] = -nom_x[5] + true_x[5];
   out_5596409222382176605[6] = -nom_x[6] + true_x[6];
   out_5596409222382176605[7] = -nom_x[7] + true_x[7];
   out_5596409222382176605[8] = -nom_x[8] + true_x[8];
   out_5596409222382176605[9] = -nom_x[9] + true_x[9];
   out_5596409222382176605[10] = -nom_x[10] + true_x[10];
   out_5596409222382176605[11] = -nom_x[11] + true_x[11];
   out_5596409222382176605[12] = -nom_x[12] + true_x[12];
   out_5596409222382176605[13] = -nom_x[13] + true_x[13];
   out_5596409222382176605[14] = -nom_x[14] + true_x[14];
   out_5596409222382176605[15] = -nom_x[15] + true_x[15];
   out_5596409222382176605[16] = -nom_x[16] + true_x[16];
   out_5596409222382176605[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_515640822301415464) {
   out_515640822301415464[0] = 1.0;
   out_515640822301415464[1] = 0.0;
   out_515640822301415464[2] = 0.0;
   out_515640822301415464[3] = 0.0;
   out_515640822301415464[4] = 0.0;
   out_515640822301415464[5] = 0.0;
   out_515640822301415464[6] = 0.0;
   out_515640822301415464[7] = 0.0;
   out_515640822301415464[8] = 0.0;
   out_515640822301415464[9] = 0.0;
   out_515640822301415464[10] = 0.0;
   out_515640822301415464[11] = 0.0;
   out_515640822301415464[12] = 0.0;
   out_515640822301415464[13] = 0.0;
   out_515640822301415464[14] = 0.0;
   out_515640822301415464[15] = 0.0;
   out_515640822301415464[16] = 0.0;
   out_515640822301415464[17] = 0.0;
   out_515640822301415464[18] = 0.0;
   out_515640822301415464[19] = 1.0;
   out_515640822301415464[20] = 0.0;
   out_515640822301415464[21] = 0.0;
   out_515640822301415464[22] = 0.0;
   out_515640822301415464[23] = 0.0;
   out_515640822301415464[24] = 0.0;
   out_515640822301415464[25] = 0.0;
   out_515640822301415464[26] = 0.0;
   out_515640822301415464[27] = 0.0;
   out_515640822301415464[28] = 0.0;
   out_515640822301415464[29] = 0.0;
   out_515640822301415464[30] = 0.0;
   out_515640822301415464[31] = 0.0;
   out_515640822301415464[32] = 0.0;
   out_515640822301415464[33] = 0.0;
   out_515640822301415464[34] = 0.0;
   out_515640822301415464[35] = 0.0;
   out_515640822301415464[36] = 0.0;
   out_515640822301415464[37] = 0.0;
   out_515640822301415464[38] = 1.0;
   out_515640822301415464[39] = 0.0;
   out_515640822301415464[40] = 0.0;
   out_515640822301415464[41] = 0.0;
   out_515640822301415464[42] = 0.0;
   out_515640822301415464[43] = 0.0;
   out_515640822301415464[44] = 0.0;
   out_515640822301415464[45] = 0.0;
   out_515640822301415464[46] = 0.0;
   out_515640822301415464[47] = 0.0;
   out_515640822301415464[48] = 0.0;
   out_515640822301415464[49] = 0.0;
   out_515640822301415464[50] = 0.0;
   out_515640822301415464[51] = 0.0;
   out_515640822301415464[52] = 0.0;
   out_515640822301415464[53] = 0.0;
   out_515640822301415464[54] = 0.0;
   out_515640822301415464[55] = 0.0;
   out_515640822301415464[56] = 0.0;
   out_515640822301415464[57] = 1.0;
   out_515640822301415464[58] = 0.0;
   out_515640822301415464[59] = 0.0;
   out_515640822301415464[60] = 0.0;
   out_515640822301415464[61] = 0.0;
   out_515640822301415464[62] = 0.0;
   out_515640822301415464[63] = 0.0;
   out_515640822301415464[64] = 0.0;
   out_515640822301415464[65] = 0.0;
   out_515640822301415464[66] = 0.0;
   out_515640822301415464[67] = 0.0;
   out_515640822301415464[68] = 0.0;
   out_515640822301415464[69] = 0.0;
   out_515640822301415464[70] = 0.0;
   out_515640822301415464[71] = 0.0;
   out_515640822301415464[72] = 0.0;
   out_515640822301415464[73] = 0.0;
   out_515640822301415464[74] = 0.0;
   out_515640822301415464[75] = 0.0;
   out_515640822301415464[76] = 1.0;
   out_515640822301415464[77] = 0.0;
   out_515640822301415464[78] = 0.0;
   out_515640822301415464[79] = 0.0;
   out_515640822301415464[80] = 0.0;
   out_515640822301415464[81] = 0.0;
   out_515640822301415464[82] = 0.0;
   out_515640822301415464[83] = 0.0;
   out_515640822301415464[84] = 0.0;
   out_515640822301415464[85] = 0.0;
   out_515640822301415464[86] = 0.0;
   out_515640822301415464[87] = 0.0;
   out_515640822301415464[88] = 0.0;
   out_515640822301415464[89] = 0.0;
   out_515640822301415464[90] = 0.0;
   out_515640822301415464[91] = 0.0;
   out_515640822301415464[92] = 0.0;
   out_515640822301415464[93] = 0.0;
   out_515640822301415464[94] = 0.0;
   out_515640822301415464[95] = 1.0;
   out_515640822301415464[96] = 0.0;
   out_515640822301415464[97] = 0.0;
   out_515640822301415464[98] = 0.0;
   out_515640822301415464[99] = 0.0;
   out_515640822301415464[100] = 0.0;
   out_515640822301415464[101] = 0.0;
   out_515640822301415464[102] = 0.0;
   out_515640822301415464[103] = 0.0;
   out_515640822301415464[104] = 0.0;
   out_515640822301415464[105] = 0.0;
   out_515640822301415464[106] = 0.0;
   out_515640822301415464[107] = 0.0;
   out_515640822301415464[108] = 0.0;
   out_515640822301415464[109] = 0.0;
   out_515640822301415464[110] = 0.0;
   out_515640822301415464[111] = 0.0;
   out_515640822301415464[112] = 0.0;
   out_515640822301415464[113] = 0.0;
   out_515640822301415464[114] = 1.0;
   out_515640822301415464[115] = 0.0;
   out_515640822301415464[116] = 0.0;
   out_515640822301415464[117] = 0.0;
   out_515640822301415464[118] = 0.0;
   out_515640822301415464[119] = 0.0;
   out_515640822301415464[120] = 0.0;
   out_515640822301415464[121] = 0.0;
   out_515640822301415464[122] = 0.0;
   out_515640822301415464[123] = 0.0;
   out_515640822301415464[124] = 0.0;
   out_515640822301415464[125] = 0.0;
   out_515640822301415464[126] = 0.0;
   out_515640822301415464[127] = 0.0;
   out_515640822301415464[128] = 0.0;
   out_515640822301415464[129] = 0.0;
   out_515640822301415464[130] = 0.0;
   out_515640822301415464[131] = 0.0;
   out_515640822301415464[132] = 0.0;
   out_515640822301415464[133] = 1.0;
   out_515640822301415464[134] = 0.0;
   out_515640822301415464[135] = 0.0;
   out_515640822301415464[136] = 0.0;
   out_515640822301415464[137] = 0.0;
   out_515640822301415464[138] = 0.0;
   out_515640822301415464[139] = 0.0;
   out_515640822301415464[140] = 0.0;
   out_515640822301415464[141] = 0.0;
   out_515640822301415464[142] = 0.0;
   out_515640822301415464[143] = 0.0;
   out_515640822301415464[144] = 0.0;
   out_515640822301415464[145] = 0.0;
   out_515640822301415464[146] = 0.0;
   out_515640822301415464[147] = 0.0;
   out_515640822301415464[148] = 0.0;
   out_515640822301415464[149] = 0.0;
   out_515640822301415464[150] = 0.0;
   out_515640822301415464[151] = 0.0;
   out_515640822301415464[152] = 1.0;
   out_515640822301415464[153] = 0.0;
   out_515640822301415464[154] = 0.0;
   out_515640822301415464[155] = 0.0;
   out_515640822301415464[156] = 0.0;
   out_515640822301415464[157] = 0.0;
   out_515640822301415464[158] = 0.0;
   out_515640822301415464[159] = 0.0;
   out_515640822301415464[160] = 0.0;
   out_515640822301415464[161] = 0.0;
   out_515640822301415464[162] = 0.0;
   out_515640822301415464[163] = 0.0;
   out_515640822301415464[164] = 0.0;
   out_515640822301415464[165] = 0.0;
   out_515640822301415464[166] = 0.0;
   out_515640822301415464[167] = 0.0;
   out_515640822301415464[168] = 0.0;
   out_515640822301415464[169] = 0.0;
   out_515640822301415464[170] = 0.0;
   out_515640822301415464[171] = 1.0;
   out_515640822301415464[172] = 0.0;
   out_515640822301415464[173] = 0.0;
   out_515640822301415464[174] = 0.0;
   out_515640822301415464[175] = 0.0;
   out_515640822301415464[176] = 0.0;
   out_515640822301415464[177] = 0.0;
   out_515640822301415464[178] = 0.0;
   out_515640822301415464[179] = 0.0;
   out_515640822301415464[180] = 0.0;
   out_515640822301415464[181] = 0.0;
   out_515640822301415464[182] = 0.0;
   out_515640822301415464[183] = 0.0;
   out_515640822301415464[184] = 0.0;
   out_515640822301415464[185] = 0.0;
   out_515640822301415464[186] = 0.0;
   out_515640822301415464[187] = 0.0;
   out_515640822301415464[188] = 0.0;
   out_515640822301415464[189] = 0.0;
   out_515640822301415464[190] = 1.0;
   out_515640822301415464[191] = 0.0;
   out_515640822301415464[192] = 0.0;
   out_515640822301415464[193] = 0.0;
   out_515640822301415464[194] = 0.0;
   out_515640822301415464[195] = 0.0;
   out_515640822301415464[196] = 0.0;
   out_515640822301415464[197] = 0.0;
   out_515640822301415464[198] = 0.0;
   out_515640822301415464[199] = 0.0;
   out_515640822301415464[200] = 0.0;
   out_515640822301415464[201] = 0.0;
   out_515640822301415464[202] = 0.0;
   out_515640822301415464[203] = 0.0;
   out_515640822301415464[204] = 0.0;
   out_515640822301415464[205] = 0.0;
   out_515640822301415464[206] = 0.0;
   out_515640822301415464[207] = 0.0;
   out_515640822301415464[208] = 0.0;
   out_515640822301415464[209] = 1.0;
   out_515640822301415464[210] = 0.0;
   out_515640822301415464[211] = 0.0;
   out_515640822301415464[212] = 0.0;
   out_515640822301415464[213] = 0.0;
   out_515640822301415464[214] = 0.0;
   out_515640822301415464[215] = 0.0;
   out_515640822301415464[216] = 0.0;
   out_515640822301415464[217] = 0.0;
   out_515640822301415464[218] = 0.0;
   out_515640822301415464[219] = 0.0;
   out_515640822301415464[220] = 0.0;
   out_515640822301415464[221] = 0.0;
   out_515640822301415464[222] = 0.0;
   out_515640822301415464[223] = 0.0;
   out_515640822301415464[224] = 0.0;
   out_515640822301415464[225] = 0.0;
   out_515640822301415464[226] = 0.0;
   out_515640822301415464[227] = 0.0;
   out_515640822301415464[228] = 1.0;
   out_515640822301415464[229] = 0.0;
   out_515640822301415464[230] = 0.0;
   out_515640822301415464[231] = 0.0;
   out_515640822301415464[232] = 0.0;
   out_515640822301415464[233] = 0.0;
   out_515640822301415464[234] = 0.0;
   out_515640822301415464[235] = 0.0;
   out_515640822301415464[236] = 0.0;
   out_515640822301415464[237] = 0.0;
   out_515640822301415464[238] = 0.0;
   out_515640822301415464[239] = 0.0;
   out_515640822301415464[240] = 0.0;
   out_515640822301415464[241] = 0.0;
   out_515640822301415464[242] = 0.0;
   out_515640822301415464[243] = 0.0;
   out_515640822301415464[244] = 0.0;
   out_515640822301415464[245] = 0.0;
   out_515640822301415464[246] = 0.0;
   out_515640822301415464[247] = 1.0;
   out_515640822301415464[248] = 0.0;
   out_515640822301415464[249] = 0.0;
   out_515640822301415464[250] = 0.0;
   out_515640822301415464[251] = 0.0;
   out_515640822301415464[252] = 0.0;
   out_515640822301415464[253] = 0.0;
   out_515640822301415464[254] = 0.0;
   out_515640822301415464[255] = 0.0;
   out_515640822301415464[256] = 0.0;
   out_515640822301415464[257] = 0.0;
   out_515640822301415464[258] = 0.0;
   out_515640822301415464[259] = 0.0;
   out_515640822301415464[260] = 0.0;
   out_515640822301415464[261] = 0.0;
   out_515640822301415464[262] = 0.0;
   out_515640822301415464[263] = 0.0;
   out_515640822301415464[264] = 0.0;
   out_515640822301415464[265] = 0.0;
   out_515640822301415464[266] = 1.0;
   out_515640822301415464[267] = 0.0;
   out_515640822301415464[268] = 0.0;
   out_515640822301415464[269] = 0.0;
   out_515640822301415464[270] = 0.0;
   out_515640822301415464[271] = 0.0;
   out_515640822301415464[272] = 0.0;
   out_515640822301415464[273] = 0.0;
   out_515640822301415464[274] = 0.0;
   out_515640822301415464[275] = 0.0;
   out_515640822301415464[276] = 0.0;
   out_515640822301415464[277] = 0.0;
   out_515640822301415464[278] = 0.0;
   out_515640822301415464[279] = 0.0;
   out_515640822301415464[280] = 0.0;
   out_515640822301415464[281] = 0.0;
   out_515640822301415464[282] = 0.0;
   out_515640822301415464[283] = 0.0;
   out_515640822301415464[284] = 0.0;
   out_515640822301415464[285] = 1.0;
   out_515640822301415464[286] = 0.0;
   out_515640822301415464[287] = 0.0;
   out_515640822301415464[288] = 0.0;
   out_515640822301415464[289] = 0.0;
   out_515640822301415464[290] = 0.0;
   out_515640822301415464[291] = 0.0;
   out_515640822301415464[292] = 0.0;
   out_515640822301415464[293] = 0.0;
   out_515640822301415464[294] = 0.0;
   out_515640822301415464[295] = 0.0;
   out_515640822301415464[296] = 0.0;
   out_515640822301415464[297] = 0.0;
   out_515640822301415464[298] = 0.0;
   out_515640822301415464[299] = 0.0;
   out_515640822301415464[300] = 0.0;
   out_515640822301415464[301] = 0.0;
   out_515640822301415464[302] = 0.0;
   out_515640822301415464[303] = 0.0;
   out_515640822301415464[304] = 1.0;
   out_515640822301415464[305] = 0.0;
   out_515640822301415464[306] = 0.0;
   out_515640822301415464[307] = 0.0;
   out_515640822301415464[308] = 0.0;
   out_515640822301415464[309] = 0.0;
   out_515640822301415464[310] = 0.0;
   out_515640822301415464[311] = 0.0;
   out_515640822301415464[312] = 0.0;
   out_515640822301415464[313] = 0.0;
   out_515640822301415464[314] = 0.0;
   out_515640822301415464[315] = 0.0;
   out_515640822301415464[316] = 0.0;
   out_515640822301415464[317] = 0.0;
   out_515640822301415464[318] = 0.0;
   out_515640822301415464[319] = 0.0;
   out_515640822301415464[320] = 0.0;
   out_515640822301415464[321] = 0.0;
   out_515640822301415464[322] = 0.0;
   out_515640822301415464[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_7856279068596961620) {
   out_7856279068596961620[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_7856279068596961620[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_7856279068596961620[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_7856279068596961620[3] = dt*state[12] + state[3];
   out_7856279068596961620[4] = dt*state[13] + state[4];
   out_7856279068596961620[5] = dt*state[14] + state[5];
   out_7856279068596961620[6] = state[6];
   out_7856279068596961620[7] = state[7];
   out_7856279068596961620[8] = state[8];
   out_7856279068596961620[9] = state[9];
   out_7856279068596961620[10] = state[10];
   out_7856279068596961620[11] = state[11];
   out_7856279068596961620[12] = state[12];
   out_7856279068596961620[13] = state[13];
   out_7856279068596961620[14] = state[14];
   out_7856279068596961620[15] = state[15];
   out_7856279068596961620[16] = state[16];
   out_7856279068596961620[17] = state[17];
}
void F_fun(double *state, double dt, double *out_5078499193012959605) {
   out_5078499193012959605[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5078499193012959605[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5078499193012959605[2] = 0;
   out_5078499193012959605[3] = 0;
   out_5078499193012959605[4] = 0;
   out_5078499193012959605[5] = 0;
   out_5078499193012959605[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5078499193012959605[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5078499193012959605[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5078499193012959605[9] = 0;
   out_5078499193012959605[10] = 0;
   out_5078499193012959605[11] = 0;
   out_5078499193012959605[12] = 0;
   out_5078499193012959605[13] = 0;
   out_5078499193012959605[14] = 0;
   out_5078499193012959605[15] = 0;
   out_5078499193012959605[16] = 0;
   out_5078499193012959605[17] = 0;
   out_5078499193012959605[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5078499193012959605[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5078499193012959605[20] = 0;
   out_5078499193012959605[21] = 0;
   out_5078499193012959605[22] = 0;
   out_5078499193012959605[23] = 0;
   out_5078499193012959605[24] = 0;
   out_5078499193012959605[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5078499193012959605[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5078499193012959605[27] = 0;
   out_5078499193012959605[28] = 0;
   out_5078499193012959605[29] = 0;
   out_5078499193012959605[30] = 0;
   out_5078499193012959605[31] = 0;
   out_5078499193012959605[32] = 0;
   out_5078499193012959605[33] = 0;
   out_5078499193012959605[34] = 0;
   out_5078499193012959605[35] = 0;
   out_5078499193012959605[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5078499193012959605[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5078499193012959605[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5078499193012959605[39] = 0;
   out_5078499193012959605[40] = 0;
   out_5078499193012959605[41] = 0;
   out_5078499193012959605[42] = 0;
   out_5078499193012959605[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5078499193012959605[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5078499193012959605[45] = 0;
   out_5078499193012959605[46] = 0;
   out_5078499193012959605[47] = 0;
   out_5078499193012959605[48] = 0;
   out_5078499193012959605[49] = 0;
   out_5078499193012959605[50] = 0;
   out_5078499193012959605[51] = 0;
   out_5078499193012959605[52] = 0;
   out_5078499193012959605[53] = 0;
   out_5078499193012959605[54] = 0;
   out_5078499193012959605[55] = 0;
   out_5078499193012959605[56] = 0;
   out_5078499193012959605[57] = 1;
   out_5078499193012959605[58] = 0;
   out_5078499193012959605[59] = 0;
   out_5078499193012959605[60] = 0;
   out_5078499193012959605[61] = 0;
   out_5078499193012959605[62] = 0;
   out_5078499193012959605[63] = 0;
   out_5078499193012959605[64] = 0;
   out_5078499193012959605[65] = 0;
   out_5078499193012959605[66] = dt;
   out_5078499193012959605[67] = 0;
   out_5078499193012959605[68] = 0;
   out_5078499193012959605[69] = 0;
   out_5078499193012959605[70] = 0;
   out_5078499193012959605[71] = 0;
   out_5078499193012959605[72] = 0;
   out_5078499193012959605[73] = 0;
   out_5078499193012959605[74] = 0;
   out_5078499193012959605[75] = 0;
   out_5078499193012959605[76] = 1;
   out_5078499193012959605[77] = 0;
   out_5078499193012959605[78] = 0;
   out_5078499193012959605[79] = 0;
   out_5078499193012959605[80] = 0;
   out_5078499193012959605[81] = 0;
   out_5078499193012959605[82] = 0;
   out_5078499193012959605[83] = 0;
   out_5078499193012959605[84] = 0;
   out_5078499193012959605[85] = dt;
   out_5078499193012959605[86] = 0;
   out_5078499193012959605[87] = 0;
   out_5078499193012959605[88] = 0;
   out_5078499193012959605[89] = 0;
   out_5078499193012959605[90] = 0;
   out_5078499193012959605[91] = 0;
   out_5078499193012959605[92] = 0;
   out_5078499193012959605[93] = 0;
   out_5078499193012959605[94] = 0;
   out_5078499193012959605[95] = 1;
   out_5078499193012959605[96] = 0;
   out_5078499193012959605[97] = 0;
   out_5078499193012959605[98] = 0;
   out_5078499193012959605[99] = 0;
   out_5078499193012959605[100] = 0;
   out_5078499193012959605[101] = 0;
   out_5078499193012959605[102] = 0;
   out_5078499193012959605[103] = 0;
   out_5078499193012959605[104] = dt;
   out_5078499193012959605[105] = 0;
   out_5078499193012959605[106] = 0;
   out_5078499193012959605[107] = 0;
   out_5078499193012959605[108] = 0;
   out_5078499193012959605[109] = 0;
   out_5078499193012959605[110] = 0;
   out_5078499193012959605[111] = 0;
   out_5078499193012959605[112] = 0;
   out_5078499193012959605[113] = 0;
   out_5078499193012959605[114] = 1;
   out_5078499193012959605[115] = 0;
   out_5078499193012959605[116] = 0;
   out_5078499193012959605[117] = 0;
   out_5078499193012959605[118] = 0;
   out_5078499193012959605[119] = 0;
   out_5078499193012959605[120] = 0;
   out_5078499193012959605[121] = 0;
   out_5078499193012959605[122] = 0;
   out_5078499193012959605[123] = 0;
   out_5078499193012959605[124] = 0;
   out_5078499193012959605[125] = 0;
   out_5078499193012959605[126] = 0;
   out_5078499193012959605[127] = 0;
   out_5078499193012959605[128] = 0;
   out_5078499193012959605[129] = 0;
   out_5078499193012959605[130] = 0;
   out_5078499193012959605[131] = 0;
   out_5078499193012959605[132] = 0;
   out_5078499193012959605[133] = 1;
   out_5078499193012959605[134] = 0;
   out_5078499193012959605[135] = 0;
   out_5078499193012959605[136] = 0;
   out_5078499193012959605[137] = 0;
   out_5078499193012959605[138] = 0;
   out_5078499193012959605[139] = 0;
   out_5078499193012959605[140] = 0;
   out_5078499193012959605[141] = 0;
   out_5078499193012959605[142] = 0;
   out_5078499193012959605[143] = 0;
   out_5078499193012959605[144] = 0;
   out_5078499193012959605[145] = 0;
   out_5078499193012959605[146] = 0;
   out_5078499193012959605[147] = 0;
   out_5078499193012959605[148] = 0;
   out_5078499193012959605[149] = 0;
   out_5078499193012959605[150] = 0;
   out_5078499193012959605[151] = 0;
   out_5078499193012959605[152] = 1;
   out_5078499193012959605[153] = 0;
   out_5078499193012959605[154] = 0;
   out_5078499193012959605[155] = 0;
   out_5078499193012959605[156] = 0;
   out_5078499193012959605[157] = 0;
   out_5078499193012959605[158] = 0;
   out_5078499193012959605[159] = 0;
   out_5078499193012959605[160] = 0;
   out_5078499193012959605[161] = 0;
   out_5078499193012959605[162] = 0;
   out_5078499193012959605[163] = 0;
   out_5078499193012959605[164] = 0;
   out_5078499193012959605[165] = 0;
   out_5078499193012959605[166] = 0;
   out_5078499193012959605[167] = 0;
   out_5078499193012959605[168] = 0;
   out_5078499193012959605[169] = 0;
   out_5078499193012959605[170] = 0;
   out_5078499193012959605[171] = 1;
   out_5078499193012959605[172] = 0;
   out_5078499193012959605[173] = 0;
   out_5078499193012959605[174] = 0;
   out_5078499193012959605[175] = 0;
   out_5078499193012959605[176] = 0;
   out_5078499193012959605[177] = 0;
   out_5078499193012959605[178] = 0;
   out_5078499193012959605[179] = 0;
   out_5078499193012959605[180] = 0;
   out_5078499193012959605[181] = 0;
   out_5078499193012959605[182] = 0;
   out_5078499193012959605[183] = 0;
   out_5078499193012959605[184] = 0;
   out_5078499193012959605[185] = 0;
   out_5078499193012959605[186] = 0;
   out_5078499193012959605[187] = 0;
   out_5078499193012959605[188] = 0;
   out_5078499193012959605[189] = 0;
   out_5078499193012959605[190] = 1;
   out_5078499193012959605[191] = 0;
   out_5078499193012959605[192] = 0;
   out_5078499193012959605[193] = 0;
   out_5078499193012959605[194] = 0;
   out_5078499193012959605[195] = 0;
   out_5078499193012959605[196] = 0;
   out_5078499193012959605[197] = 0;
   out_5078499193012959605[198] = 0;
   out_5078499193012959605[199] = 0;
   out_5078499193012959605[200] = 0;
   out_5078499193012959605[201] = 0;
   out_5078499193012959605[202] = 0;
   out_5078499193012959605[203] = 0;
   out_5078499193012959605[204] = 0;
   out_5078499193012959605[205] = 0;
   out_5078499193012959605[206] = 0;
   out_5078499193012959605[207] = 0;
   out_5078499193012959605[208] = 0;
   out_5078499193012959605[209] = 1;
   out_5078499193012959605[210] = 0;
   out_5078499193012959605[211] = 0;
   out_5078499193012959605[212] = 0;
   out_5078499193012959605[213] = 0;
   out_5078499193012959605[214] = 0;
   out_5078499193012959605[215] = 0;
   out_5078499193012959605[216] = 0;
   out_5078499193012959605[217] = 0;
   out_5078499193012959605[218] = 0;
   out_5078499193012959605[219] = 0;
   out_5078499193012959605[220] = 0;
   out_5078499193012959605[221] = 0;
   out_5078499193012959605[222] = 0;
   out_5078499193012959605[223] = 0;
   out_5078499193012959605[224] = 0;
   out_5078499193012959605[225] = 0;
   out_5078499193012959605[226] = 0;
   out_5078499193012959605[227] = 0;
   out_5078499193012959605[228] = 1;
   out_5078499193012959605[229] = 0;
   out_5078499193012959605[230] = 0;
   out_5078499193012959605[231] = 0;
   out_5078499193012959605[232] = 0;
   out_5078499193012959605[233] = 0;
   out_5078499193012959605[234] = 0;
   out_5078499193012959605[235] = 0;
   out_5078499193012959605[236] = 0;
   out_5078499193012959605[237] = 0;
   out_5078499193012959605[238] = 0;
   out_5078499193012959605[239] = 0;
   out_5078499193012959605[240] = 0;
   out_5078499193012959605[241] = 0;
   out_5078499193012959605[242] = 0;
   out_5078499193012959605[243] = 0;
   out_5078499193012959605[244] = 0;
   out_5078499193012959605[245] = 0;
   out_5078499193012959605[246] = 0;
   out_5078499193012959605[247] = 1;
   out_5078499193012959605[248] = 0;
   out_5078499193012959605[249] = 0;
   out_5078499193012959605[250] = 0;
   out_5078499193012959605[251] = 0;
   out_5078499193012959605[252] = 0;
   out_5078499193012959605[253] = 0;
   out_5078499193012959605[254] = 0;
   out_5078499193012959605[255] = 0;
   out_5078499193012959605[256] = 0;
   out_5078499193012959605[257] = 0;
   out_5078499193012959605[258] = 0;
   out_5078499193012959605[259] = 0;
   out_5078499193012959605[260] = 0;
   out_5078499193012959605[261] = 0;
   out_5078499193012959605[262] = 0;
   out_5078499193012959605[263] = 0;
   out_5078499193012959605[264] = 0;
   out_5078499193012959605[265] = 0;
   out_5078499193012959605[266] = 1;
   out_5078499193012959605[267] = 0;
   out_5078499193012959605[268] = 0;
   out_5078499193012959605[269] = 0;
   out_5078499193012959605[270] = 0;
   out_5078499193012959605[271] = 0;
   out_5078499193012959605[272] = 0;
   out_5078499193012959605[273] = 0;
   out_5078499193012959605[274] = 0;
   out_5078499193012959605[275] = 0;
   out_5078499193012959605[276] = 0;
   out_5078499193012959605[277] = 0;
   out_5078499193012959605[278] = 0;
   out_5078499193012959605[279] = 0;
   out_5078499193012959605[280] = 0;
   out_5078499193012959605[281] = 0;
   out_5078499193012959605[282] = 0;
   out_5078499193012959605[283] = 0;
   out_5078499193012959605[284] = 0;
   out_5078499193012959605[285] = 1;
   out_5078499193012959605[286] = 0;
   out_5078499193012959605[287] = 0;
   out_5078499193012959605[288] = 0;
   out_5078499193012959605[289] = 0;
   out_5078499193012959605[290] = 0;
   out_5078499193012959605[291] = 0;
   out_5078499193012959605[292] = 0;
   out_5078499193012959605[293] = 0;
   out_5078499193012959605[294] = 0;
   out_5078499193012959605[295] = 0;
   out_5078499193012959605[296] = 0;
   out_5078499193012959605[297] = 0;
   out_5078499193012959605[298] = 0;
   out_5078499193012959605[299] = 0;
   out_5078499193012959605[300] = 0;
   out_5078499193012959605[301] = 0;
   out_5078499193012959605[302] = 0;
   out_5078499193012959605[303] = 0;
   out_5078499193012959605[304] = 1;
   out_5078499193012959605[305] = 0;
   out_5078499193012959605[306] = 0;
   out_5078499193012959605[307] = 0;
   out_5078499193012959605[308] = 0;
   out_5078499193012959605[309] = 0;
   out_5078499193012959605[310] = 0;
   out_5078499193012959605[311] = 0;
   out_5078499193012959605[312] = 0;
   out_5078499193012959605[313] = 0;
   out_5078499193012959605[314] = 0;
   out_5078499193012959605[315] = 0;
   out_5078499193012959605[316] = 0;
   out_5078499193012959605[317] = 0;
   out_5078499193012959605[318] = 0;
   out_5078499193012959605[319] = 0;
   out_5078499193012959605[320] = 0;
   out_5078499193012959605[321] = 0;
   out_5078499193012959605[322] = 0;
   out_5078499193012959605[323] = 1;
}
void h_4(double *state, double *unused, double *out_393920892982647322) {
   out_393920892982647322[0] = state[6] + state[9];
   out_393920892982647322[1] = state[7] + state[10];
   out_393920892982647322[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_5668159207340496199) {
   out_5668159207340496199[0] = 0;
   out_5668159207340496199[1] = 0;
   out_5668159207340496199[2] = 0;
   out_5668159207340496199[3] = 0;
   out_5668159207340496199[4] = 0;
   out_5668159207340496199[5] = 0;
   out_5668159207340496199[6] = 1;
   out_5668159207340496199[7] = 0;
   out_5668159207340496199[8] = 0;
   out_5668159207340496199[9] = 1;
   out_5668159207340496199[10] = 0;
   out_5668159207340496199[11] = 0;
   out_5668159207340496199[12] = 0;
   out_5668159207340496199[13] = 0;
   out_5668159207340496199[14] = 0;
   out_5668159207340496199[15] = 0;
   out_5668159207340496199[16] = 0;
   out_5668159207340496199[17] = 0;
   out_5668159207340496199[18] = 0;
   out_5668159207340496199[19] = 0;
   out_5668159207340496199[20] = 0;
   out_5668159207340496199[21] = 0;
   out_5668159207340496199[22] = 0;
   out_5668159207340496199[23] = 0;
   out_5668159207340496199[24] = 0;
   out_5668159207340496199[25] = 1;
   out_5668159207340496199[26] = 0;
   out_5668159207340496199[27] = 0;
   out_5668159207340496199[28] = 1;
   out_5668159207340496199[29] = 0;
   out_5668159207340496199[30] = 0;
   out_5668159207340496199[31] = 0;
   out_5668159207340496199[32] = 0;
   out_5668159207340496199[33] = 0;
   out_5668159207340496199[34] = 0;
   out_5668159207340496199[35] = 0;
   out_5668159207340496199[36] = 0;
   out_5668159207340496199[37] = 0;
   out_5668159207340496199[38] = 0;
   out_5668159207340496199[39] = 0;
   out_5668159207340496199[40] = 0;
   out_5668159207340496199[41] = 0;
   out_5668159207340496199[42] = 0;
   out_5668159207340496199[43] = 0;
   out_5668159207340496199[44] = 1;
   out_5668159207340496199[45] = 0;
   out_5668159207340496199[46] = 0;
   out_5668159207340496199[47] = 1;
   out_5668159207340496199[48] = 0;
   out_5668159207340496199[49] = 0;
   out_5668159207340496199[50] = 0;
   out_5668159207340496199[51] = 0;
   out_5668159207340496199[52] = 0;
   out_5668159207340496199[53] = 0;
}
void h_10(double *state, double *unused, double *out_57922185167238945) {
   out_57922185167238945[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_57922185167238945[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_57922185167238945[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_6419819878476661173) {
   out_6419819878476661173[0] = 0;
   out_6419819878476661173[1] = 9.8100000000000005*cos(state[1]);
   out_6419819878476661173[2] = 0;
   out_6419819878476661173[3] = 0;
   out_6419819878476661173[4] = -state[8];
   out_6419819878476661173[5] = state[7];
   out_6419819878476661173[6] = 0;
   out_6419819878476661173[7] = state[5];
   out_6419819878476661173[8] = -state[4];
   out_6419819878476661173[9] = 0;
   out_6419819878476661173[10] = 0;
   out_6419819878476661173[11] = 0;
   out_6419819878476661173[12] = 1;
   out_6419819878476661173[13] = 0;
   out_6419819878476661173[14] = 0;
   out_6419819878476661173[15] = 1;
   out_6419819878476661173[16] = 0;
   out_6419819878476661173[17] = 0;
   out_6419819878476661173[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_6419819878476661173[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_6419819878476661173[20] = 0;
   out_6419819878476661173[21] = state[8];
   out_6419819878476661173[22] = 0;
   out_6419819878476661173[23] = -state[6];
   out_6419819878476661173[24] = -state[5];
   out_6419819878476661173[25] = 0;
   out_6419819878476661173[26] = state[3];
   out_6419819878476661173[27] = 0;
   out_6419819878476661173[28] = 0;
   out_6419819878476661173[29] = 0;
   out_6419819878476661173[30] = 0;
   out_6419819878476661173[31] = 1;
   out_6419819878476661173[32] = 0;
   out_6419819878476661173[33] = 0;
   out_6419819878476661173[34] = 1;
   out_6419819878476661173[35] = 0;
   out_6419819878476661173[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_6419819878476661173[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_6419819878476661173[38] = 0;
   out_6419819878476661173[39] = -state[7];
   out_6419819878476661173[40] = state[6];
   out_6419819878476661173[41] = 0;
   out_6419819878476661173[42] = state[4];
   out_6419819878476661173[43] = -state[3];
   out_6419819878476661173[44] = 0;
   out_6419819878476661173[45] = 0;
   out_6419819878476661173[46] = 0;
   out_6419819878476661173[47] = 0;
   out_6419819878476661173[48] = 0;
   out_6419819878476661173[49] = 0;
   out_6419819878476661173[50] = 1;
   out_6419819878476661173[51] = 0;
   out_6419819878476661173[52] = 0;
   out_6419819878476661173[53] = 1;
}
void h_13(double *state, double *unused, double *out_5276078068076391756) {
   out_5276078068076391756[0] = state[3];
   out_5276078068076391756[1] = state[4];
   out_5276078068076391756[2] = state[5];
}
void H_13(double *state, double *unused, double *out_1834403744037972175) {
   out_1834403744037972175[0] = 0;
   out_1834403744037972175[1] = 0;
   out_1834403744037972175[2] = 0;
   out_1834403744037972175[3] = 1;
   out_1834403744037972175[4] = 0;
   out_1834403744037972175[5] = 0;
   out_1834403744037972175[6] = 0;
   out_1834403744037972175[7] = 0;
   out_1834403744037972175[8] = 0;
   out_1834403744037972175[9] = 0;
   out_1834403744037972175[10] = 0;
   out_1834403744037972175[11] = 0;
   out_1834403744037972175[12] = 0;
   out_1834403744037972175[13] = 0;
   out_1834403744037972175[14] = 0;
   out_1834403744037972175[15] = 0;
   out_1834403744037972175[16] = 0;
   out_1834403744037972175[17] = 0;
   out_1834403744037972175[18] = 0;
   out_1834403744037972175[19] = 0;
   out_1834403744037972175[20] = 0;
   out_1834403744037972175[21] = 0;
   out_1834403744037972175[22] = 1;
   out_1834403744037972175[23] = 0;
   out_1834403744037972175[24] = 0;
   out_1834403744037972175[25] = 0;
   out_1834403744037972175[26] = 0;
   out_1834403744037972175[27] = 0;
   out_1834403744037972175[28] = 0;
   out_1834403744037972175[29] = 0;
   out_1834403744037972175[30] = 0;
   out_1834403744037972175[31] = 0;
   out_1834403744037972175[32] = 0;
   out_1834403744037972175[33] = 0;
   out_1834403744037972175[34] = 0;
   out_1834403744037972175[35] = 0;
   out_1834403744037972175[36] = 0;
   out_1834403744037972175[37] = 0;
   out_1834403744037972175[38] = 0;
   out_1834403744037972175[39] = 0;
   out_1834403744037972175[40] = 0;
   out_1834403744037972175[41] = 1;
   out_1834403744037972175[42] = 0;
   out_1834403744037972175[43] = 0;
   out_1834403744037972175[44] = 0;
   out_1834403744037972175[45] = 0;
   out_1834403744037972175[46] = 0;
   out_1834403744037972175[47] = 0;
   out_1834403744037972175[48] = 0;
   out_1834403744037972175[49] = 0;
   out_1834403744037972175[50] = 0;
   out_1834403744037972175[51] = 0;
   out_1834403744037972175[52] = 0;
   out_1834403744037972175[53] = 0;
}
void h_14(double *state, double *unused, double *out_3863487604829489094) {
   out_3863487604829489094[0] = state[6];
   out_3863487604829489094[1] = state[7];
   out_3863487604829489094[2] = state[8];
}
void H_14(double *state, double *unused, double *out_2585370775045123903) {
   out_2585370775045123903[0] = 0;
   out_2585370775045123903[1] = 0;
   out_2585370775045123903[2] = 0;
   out_2585370775045123903[3] = 0;
   out_2585370775045123903[4] = 0;
   out_2585370775045123903[5] = 0;
   out_2585370775045123903[6] = 1;
   out_2585370775045123903[7] = 0;
   out_2585370775045123903[8] = 0;
   out_2585370775045123903[9] = 0;
   out_2585370775045123903[10] = 0;
   out_2585370775045123903[11] = 0;
   out_2585370775045123903[12] = 0;
   out_2585370775045123903[13] = 0;
   out_2585370775045123903[14] = 0;
   out_2585370775045123903[15] = 0;
   out_2585370775045123903[16] = 0;
   out_2585370775045123903[17] = 0;
   out_2585370775045123903[18] = 0;
   out_2585370775045123903[19] = 0;
   out_2585370775045123903[20] = 0;
   out_2585370775045123903[21] = 0;
   out_2585370775045123903[22] = 0;
   out_2585370775045123903[23] = 0;
   out_2585370775045123903[24] = 0;
   out_2585370775045123903[25] = 1;
   out_2585370775045123903[26] = 0;
   out_2585370775045123903[27] = 0;
   out_2585370775045123903[28] = 0;
   out_2585370775045123903[29] = 0;
   out_2585370775045123903[30] = 0;
   out_2585370775045123903[31] = 0;
   out_2585370775045123903[32] = 0;
   out_2585370775045123903[33] = 0;
   out_2585370775045123903[34] = 0;
   out_2585370775045123903[35] = 0;
   out_2585370775045123903[36] = 0;
   out_2585370775045123903[37] = 0;
   out_2585370775045123903[38] = 0;
   out_2585370775045123903[39] = 0;
   out_2585370775045123903[40] = 0;
   out_2585370775045123903[41] = 0;
   out_2585370775045123903[42] = 0;
   out_2585370775045123903[43] = 0;
   out_2585370775045123903[44] = 1;
   out_2585370775045123903[45] = 0;
   out_2585370775045123903[46] = 0;
   out_2585370775045123903[47] = 0;
   out_2585370775045123903[48] = 0;
   out_2585370775045123903[49] = 0;
   out_2585370775045123903[50] = 0;
   out_2585370775045123903[51] = 0;
   out_2585370775045123903[52] = 0;
   out_2585370775045123903[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_3567706058437479740) {
  err_fun(nom_x, delta_x, out_3567706058437479740);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5596409222382176605) {
  inv_err_fun(nom_x, true_x, out_5596409222382176605);
}
void pose_H_mod_fun(double *state, double *out_515640822301415464) {
  H_mod_fun(state, out_515640822301415464);
}
void pose_f_fun(double *state, double dt, double *out_7856279068596961620) {
  f_fun(state,  dt, out_7856279068596961620);
}
void pose_F_fun(double *state, double dt, double *out_5078499193012959605) {
  F_fun(state,  dt, out_5078499193012959605);
}
void pose_h_4(double *state, double *unused, double *out_393920892982647322) {
  h_4(state, unused, out_393920892982647322);
}
void pose_H_4(double *state, double *unused, double *out_5668159207340496199) {
  H_4(state, unused, out_5668159207340496199);
}
void pose_h_10(double *state, double *unused, double *out_57922185167238945) {
  h_10(state, unused, out_57922185167238945);
}
void pose_H_10(double *state, double *unused, double *out_6419819878476661173) {
  H_10(state, unused, out_6419819878476661173);
}
void pose_h_13(double *state, double *unused, double *out_5276078068076391756) {
  h_13(state, unused, out_5276078068076391756);
}
void pose_H_13(double *state, double *unused, double *out_1834403744037972175) {
  H_13(state, unused, out_1834403744037972175);
}
void pose_h_14(double *state, double *unused, double *out_3863487604829489094) {
  h_14(state, unused, out_3863487604829489094);
}
void pose_H_14(double *state, double *unused, double *out_2585370775045123903) {
  H_14(state, unused, out_2585370775045123903);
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
