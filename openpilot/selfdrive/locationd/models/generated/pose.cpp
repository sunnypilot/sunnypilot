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
void err_fun(double *nom_x, double *delta_x, double *out_1628795330731185778) {
   out_1628795330731185778[0] = delta_x[0] + nom_x[0];
   out_1628795330731185778[1] = delta_x[1] + nom_x[1];
   out_1628795330731185778[2] = delta_x[2] + nom_x[2];
   out_1628795330731185778[3] = delta_x[3] + nom_x[3];
   out_1628795330731185778[4] = delta_x[4] + nom_x[4];
   out_1628795330731185778[5] = delta_x[5] + nom_x[5];
   out_1628795330731185778[6] = delta_x[6] + nom_x[6];
   out_1628795330731185778[7] = delta_x[7] + nom_x[7];
   out_1628795330731185778[8] = delta_x[8] + nom_x[8];
   out_1628795330731185778[9] = delta_x[9] + nom_x[9];
   out_1628795330731185778[10] = delta_x[10] + nom_x[10];
   out_1628795330731185778[11] = delta_x[11] + nom_x[11];
   out_1628795330731185778[12] = delta_x[12] + nom_x[12];
   out_1628795330731185778[13] = delta_x[13] + nom_x[13];
   out_1628795330731185778[14] = delta_x[14] + nom_x[14];
   out_1628795330731185778[15] = delta_x[15] + nom_x[15];
   out_1628795330731185778[16] = delta_x[16] + nom_x[16];
   out_1628795330731185778[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_7715075147037496725) {
   out_7715075147037496725[0] = -nom_x[0] + true_x[0];
   out_7715075147037496725[1] = -nom_x[1] + true_x[1];
   out_7715075147037496725[2] = -nom_x[2] + true_x[2];
   out_7715075147037496725[3] = -nom_x[3] + true_x[3];
   out_7715075147037496725[4] = -nom_x[4] + true_x[4];
   out_7715075147037496725[5] = -nom_x[5] + true_x[5];
   out_7715075147037496725[6] = -nom_x[6] + true_x[6];
   out_7715075147037496725[7] = -nom_x[7] + true_x[7];
   out_7715075147037496725[8] = -nom_x[8] + true_x[8];
   out_7715075147037496725[9] = -nom_x[9] + true_x[9];
   out_7715075147037496725[10] = -nom_x[10] + true_x[10];
   out_7715075147037496725[11] = -nom_x[11] + true_x[11];
   out_7715075147037496725[12] = -nom_x[12] + true_x[12];
   out_7715075147037496725[13] = -nom_x[13] + true_x[13];
   out_7715075147037496725[14] = -nom_x[14] + true_x[14];
   out_7715075147037496725[15] = -nom_x[15] + true_x[15];
   out_7715075147037496725[16] = -nom_x[16] + true_x[16];
   out_7715075147037496725[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_1329696338927962038) {
   out_1329696338927962038[0] = 1.0;
   out_1329696338927962038[1] = 0.0;
   out_1329696338927962038[2] = 0.0;
   out_1329696338927962038[3] = 0.0;
   out_1329696338927962038[4] = 0.0;
   out_1329696338927962038[5] = 0.0;
   out_1329696338927962038[6] = 0.0;
   out_1329696338927962038[7] = 0.0;
   out_1329696338927962038[8] = 0.0;
   out_1329696338927962038[9] = 0.0;
   out_1329696338927962038[10] = 0.0;
   out_1329696338927962038[11] = 0.0;
   out_1329696338927962038[12] = 0.0;
   out_1329696338927962038[13] = 0.0;
   out_1329696338927962038[14] = 0.0;
   out_1329696338927962038[15] = 0.0;
   out_1329696338927962038[16] = 0.0;
   out_1329696338927962038[17] = 0.0;
   out_1329696338927962038[18] = 0.0;
   out_1329696338927962038[19] = 1.0;
   out_1329696338927962038[20] = 0.0;
   out_1329696338927962038[21] = 0.0;
   out_1329696338927962038[22] = 0.0;
   out_1329696338927962038[23] = 0.0;
   out_1329696338927962038[24] = 0.0;
   out_1329696338927962038[25] = 0.0;
   out_1329696338927962038[26] = 0.0;
   out_1329696338927962038[27] = 0.0;
   out_1329696338927962038[28] = 0.0;
   out_1329696338927962038[29] = 0.0;
   out_1329696338927962038[30] = 0.0;
   out_1329696338927962038[31] = 0.0;
   out_1329696338927962038[32] = 0.0;
   out_1329696338927962038[33] = 0.0;
   out_1329696338927962038[34] = 0.0;
   out_1329696338927962038[35] = 0.0;
   out_1329696338927962038[36] = 0.0;
   out_1329696338927962038[37] = 0.0;
   out_1329696338927962038[38] = 1.0;
   out_1329696338927962038[39] = 0.0;
   out_1329696338927962038[40] = 0.0;
   out_1329696338927962038[41] = 0.0;
   out_1329696338927962038[42] = 0.0;
   out_1329696338927962038[43] = 0.0;
   out_1329696338927962038[44] = 0.0;
   out_1329696338927962038[45] = 0.0;
   out_1329696338927962038[46] = 0.0;
   out_1329696338927962038[47] = 0.0;
   out_1329696338927962038[48] = 0.0;
   out_1329696338927962038[49] = 0.0;
   out_1329696338927962038[50] = 0.0;
   out_1329696338927962038[51] = 0.0;
   out_1329696338927962038[52] = 0.0;
   out_1329696338927962038[53] = 0.0;
   out_1329696338927962038[54] = 0.0;
   out_1329696338927962038[55] = 0.0;
   out_1329696338927962038[56] = 0.0;
   out_1329696338927962038[57] = 1.0;
   out_1329696338927962038[58] = 0.0;
   out_1329696338927962038[59] = 0.0;
   out_1329696338927962038[60] = 0.0;
   out_1329696338927962038[61] = 0.0;
   out_1329696338927962038[62] = 0.0;
   out_1329696338927962038[63] = 0.0;
   out_1329696338927962038[64] = 0.0;
   out_1329696338927962038[65] = 0.0;
   out_1329696338927962038[66] = 0.0;
   out_1329696338927962038[67] = 0.0;
   out_1329696338927962038[68] = 0.0;
   out_1329696338927962038[69] = 0.0;
   out_1329696338927962038[70] = 0.0;
   out_1329696338927962038[71] = 0.0;
   out_1329696338927962038[72] = 0.0;
   out_1329696338927962038[73] = 0.0;
   out_1329696338927962038[74] = 0.0;
   out_1329696338927962038[75] = 0.0;
   out_1329696338927962038[76] = 1.0;
   out_1329696338927962038[77] = 0.0;
   out_1329696338927962038[78] = 0.0;
   out_1329696338927962038[79] = 0.0;
   out_1329696338927962038[80] = 0.0;
   out_1329696338927962038[81] = 0.0;
   out_1329696338927962038[82] = 0.0;
   out_1329696338927962038[83] = 0.0;
   out_1329696338927962038[84] = 0.0;
   out_1329696338927962038[85] = 0.0;
   out_1329696338927962038[86] = 0.0;
   out_1329696338927962038[87] = 0.0;
   out_1329696338927962038[88] = 0.0;
   out_1329696338927962038[89] = 0.0;
   out_1329696338927962038[90] = 0.0;
   out_1329696338927962038[91] = 0.0;
   out_1329696338927962038[92] = 0.0;
   out_1329696338927962038[93] = 0.0;
   out_1329696338927962038[94] = 0.0;
   out_1329696338927962038[95] = 1.0;
   out_1329696338927962038[96] = 0.0;
   out_1329696338927962038[97] = 0.0;
   out_1329696338927962038[98] = 0.0;
   out_1329696338927962038[99] = 0.0;
   out_1329696338927962038[100] = 0.0;
   out_1329696338927962038[101] = 0.0;
   out_1329696338927962038[102] = 0.0;
   out_1329696338927962038[103] = 0.0;
   out_1329696338927962038[104] = 0.0;
   out_1329696338927962038[105] = 0.0;
   out_1329696338927962038[106] = 0.0;
   out_1329696338927962038[107] = 0.0;
   out_1329696338927962038[108] = 0.0;
   out_1329696338927962038[109] = 0.0;
   out_1329696338927962038[110] = 0.0;
   out_1329696338927962038[111] = 0.0;
   out_1329696338927962038[112] = 0.0;
   out_1329696338927962038[113] = 0.0;
   out_1329696338927962038[114] = 1.0;
   out_1329696338927962038[115] = 0.0;
   out_1329696338927962038[116] = 0.0;
   out_1329696338927962038[117] = 0.0;
   out_1329696338927962038[118] = 0.0;
   out_1329696338927962038[119] = 0.0;
   out_1329696338927962038[120] = 0.0;
   out_1329696338927962038[121] = 0.0;
   out_1329696338927962038[122] = 0.0;
   out_1329696338927962038[123] = 0.0;
   out_1329696338927962038[124] = 0.0;
   out_1329696338927962038[125] = 0.0;
   out_1329696338927962038[126] = 0.0;
   out_1329696338927962038[127] = 0.0;
   out_1329696338927962038[128] = 0.0;
   out_1329696338927962038[129] = 0.0;
   out_1329696338927962038[130] = 0.0;
   out_1329696338927962038[131] = 0.0;
   out_1329696338927962038[132] = 0.0;
   out_1329696338927962038[133] = 1.0;
   out_1329696338927962038[134] = 0.0;
   out_1329696338927962038[135] = 0.0;
   out_1329696338927962038[136] = 0.0;
   out_1329696338927962038[137] = 0.0;
   out_1329696338927962038[138] = 0.0;
   out_1329696338927962038[139] = 0.0;
   out_1329696338927962038[140] = 0.0;
   out_1329696338927962038[141] = 0.0;
   out_1329696338927962038[142] = 0.0;
   out_1329696338927962038[143] = 0.0;
   out_1329696338927962038[144] = 0.0;
   out_1329696338927962038[145] = 0.0;
   out_1329696338927962038[146] = 0.0;
   out_1329696338927962038[147] = 0.0;
   out_1329696338927962038[148] = 0.0;
   out_1329696338927962038[149] = 0.0;
   out_1329696338927962038[150] = 0.0;
   out_1329696338927962038[151] = 0.0;
   out_1329696338927962038[152] = 1.0;
   out_1329696338927962038[153] = 0.0;
   out_1329696338927962038[154] = 0.0;
   out_1329696338927962038[155] = 0.0;
   out_1329696338927962038[156] = 0.0;
   out_1329696338927962038[157] = 0.0;
   out_1329696338927962038[158] = 0.0;
   out_1329696338927962038[159] = 0.0;
   out_1329696338927962038[160] = 0.0;
   out_1329696338927962038[161] = 0.0;
   out_1329696338927962038[162] = 0.0;
   out_1329696338927962038[163] = 0.0;
   out_1329696338927962038[164] = 0.0;
   out_1329696338927962038[165] = 0.0;
   out_1329696338927962038[166] = 0.0;
   out_1329696338927962038[167] = 0.0;
   out_1329696338927962038[168] = 0.0;
   out_1329696338927962038[169] = 0.0;
   out_1329696338927962038[170] = 0.0;
   out_1329696338927962038[171] = 1.0;
   out_1329696338927962038[172] = 0.0;
   out_1329696338927962038[173] = 0.0;
   out_1329696338927962038[174] = 0.0;
   out_1329696338927962038[175] = 0.0;
   out_1329696338927962038[176] = 0.0;
   out_1329696338927962038[177] = 0.0;
   out_1329696338927962038[178] = 0.0;
   out_1329696338927962038[179] = 0.0;
   out_1329696338927962038[180] = 0.0;
   out_1329696338927962038[181] = 0.0;
   out_1329696338927962038[182] = 0.0;
   out_1329696338927962038[183] = 0.0;
   out_1329696338927962038[184] = 0.0;
   out_1329696338927962038[185] = 0.0;
   out_1329696338927962038[186] = 0.0;
   out_1329696338927962038[187] = 0.0;
   out_1329696338927962038[188] = 0.0;
   out_1329696338927962038[189] = 0.0;
   out_1329696338927962038[190] = 1.0;
   out_1329696338927962038[191] = 0.0;
   out_1329696338927962038[192] = 0.0;
   out_1329696338927962038[193] = 0.0;
   out_1329696338927962038[194] = 0.0;
   out_1329696338927962038[195] = 0.0;
   out_1329696338927962038[196] = 0.0;
   out_1329696338927962038[197] = 0.0;
   out_1329696338927962038[198] = 0.0;
   out_1329696338927962038[199] = 0.0;
   out_1329696338927962038[200] = 0.0;
   out_1329696338927962038[201] = 0.0;
   out_1329696338927962038[202] = 0.0;
   out_1329696338927962038[203] = 0.0;
   out_1329696338927962038[204] = 0.0;
   out_1329696338927962038[205] = 0.0;
   out_1329696338927962038[206] = 0.0;
   out_1329696338927962038[207] = 0.0;
   out_1329696338927962038[208] = 0.0;
   out_1329696338927962038[209] = 1.0;
   out_1329696338927962038[210] = 0.0;
   out_1329696338927962038[211] = 0.0;
   out_1329696338927962038[212] = 0.0;
   out_1329696338927962038[213] = 0.0;
   out_1329696338927962038[214] = 0.0;
   out_1329696338927962038[215] = 0.0;
   out_1329696338927962038[216] = 0.0;
   out_1329696338927962038[217] = 0.0;
   out_1329696338927962038[218] = 0.0;
   out_1329696338927962038[219] = 0.0;
   out_1329696338927962038[220] = 0.0;
   out_1329696338927962038[221] = 0.0;
   out_1329696338927962038[222] = 0.0;
   out_1329696338927962038[223] = 0.0;
   out_1329696338927962038[224] = 0.0;
   out_1329696338927962038[225] = 0.0;
   out_1329696338927962038[226] = 0.0;
   out_1329696338927962038[227] = 0.0;
   out_1329696338927962038[228] = 1.0;
   out_1329696338927962038[229] = 0.0;
   out_1329696338927962038[230] = 0.0;
   out_1329696338927962038[231] = 0.0;
   out_1329696338927962038[232] = 0.0;
   out_1329696338927962038[233] = 0.0;
   out_1329696338927962038[234] = 0.0;
   out_1329696338927962038[235] = 0.0;
   out_1329696338927962038[236] = 0.0;
   out_1329696338927962038[237] = 0.0;
   out_1329696338927962038[238] = 0.0;
   out_1329696338927962038[239] = 0.0;
   out_1329696338927962038[240] = 0.0;
   out_1329696338927962038[241] = 0.0;
   out_1329696338927962038[242] = 0.0;
   out_1329696338927962038[243] = 0.0;
   out_1329696338927962038[244] = 0.0;
   out_1329696338927962038[245] = 0.0;
   out_1329696338927962038[246] = 0.0;
   out_1329696338927962038[247] = 1.0;
   out_1329696338927962038[248] = 0.0;
   out_1329696338927962038[249] = 0.0;
   out_1329696338927962038[250] = 0.0;
   out_1329696338927962038[251] = 0.0;
   out_1329696338927962038[252] = 0.0;
   out_1329696338927962038[253] = 0.0;
   out_1329696338927962038[254] = 0.0;
   out_1329696338927962038[255] = 0.0;
   out_1329696338927962038[256] = 0.0;
   out_1329696338927962038[257] = 0.0;
   out_1329696338927962038[258] = 0.0;
   out_1329696338927962038[259] = 0.0;
   out_1329696338927962038[260] = 0.0;
   out_1329696338927962038[261] = 0.0;
   out_1329696338927962038[262] = 0.0;
   out_1329696338927962038[263] = 0.0;
   out_1329696338927962038[264] = 0.0;
   out_1329696338927962038[265] = 0.0;
   out_1329696338927962038[266] = 1.0;
   out_1329696338927962038[267] = 0.0;
   out_1329696338927962038[268] = 0.0;
   out_1329696338927962038[269] = 0.0;
   out_1329696338927962038[270] = 0.0;
   out_1329696338927962038[271] = 0.0;
   out_1329696338927962038[272] = 0.0;
   out_1329696338927962038[273] = 0.0;
   out_1329696338927962038[274] = 0.0;
   out_1329696338927962038[275] = 0.0;
   out_1329696338927962038[276] = 0.0;
   out_1329696338927962038[277] = 0.0;
   out_1329696338927962038[278] = 0.0;
   out_1329696338927962038[279] = 0.0;
   out_1329696338927962038[280] = 0.0;
   out_1329696338927962038[281] = 0.0;
   out_1329696338927962038[282] = 0.0;
   out_1329696338927962038[283] = 0.0;
   out_1329696338927962038[284] = 0.0;
   out_1329696338927962038[285] = 1.0;
   out_1329696338927962038[286] = 0.0;
   out_1329696338927962038[287] = 0.0;
   out_1329696338927962038[288] = 0.0;
   out_1329696338927962038[289] = 0.0;
   out_1329696338927962038[290] = 0.0;
   out_1329696338927962038[291] = 0.0;
   out_1329696338927962038[292] = 0.0;
   out_1329696338927962038[293] = 0.0;
   out_1329696338927962038[294] = 0.0;
   out_1329696338927962038[295] = 0.0;
   out_1329696338927962038[296] = 0.0;
   out_1329696338927962038[297] = 0.0;
   out_1329696338927962038[298] = 0.0;
   out_1329696338927962038[299] = 0.0;
   out_1329696338927962038[300] = 0.0;
   out_1329696338927962038[301] = 0.0;
   out_1329696338927962038[302] = 0.0;
   out_1329696338927962038[303] = 0.0;
   out_1329696338927962038[304] = 1.0;
   out_1329696338927962038[305] = 0.0;
   out_1329696338927962038[306] = 0.0;
   out_1329696338927962038[307] = 0.0;
   out_1329696338927962038[308] = 0.0;
   out_1329696338927962038[309] = 0.0;
   out_1329696338927962038[310] = 0.0;
   out_1329696338927962038[311] = 0.0;
   out_1329696338927962038[312] = 0.0;
   out_1329696338927962038[313] = 0.0;
   out_1329696338927962038[314] = 0.0;
   out_1329696338927962038[315] = 0.0;
   out_1329696338927962038[316] = 0.0;
   out_1329696338927962038[317] = 0.0;
   out_1329696338927962038[318] = 0.0;
   out_1329696338927962038[319] = 0.0;
   out_1329696338927962038[320] = 0.0;
   out_1329696338927962038[321] = 0.0;
   out_1329696338927962038[322] = 0.0;
   out_1329696338927962038[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_8951708599628450241) {
   out_8951708599628450241[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_8951708599628450241[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_8951708599628450241[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_8951708599628450241[3] = dt*state[12] + state[3];
   out_8951708599628450241[4] = dt*state[13] + state[4];
   out_8951708599628450241[5] = dt*state[14] + state[5];
   out_8951708599628450241[6] = state[6];
   out_8951708599628450241[7] = state[7];
   out_8951708599628450241[8] = state[8];
   out_8951708599628450241[9] = state[9];
   out_8951708599628450241[10] = state[10];
   out_8951708599628450241[11] = state[11];
   out_8951708599628450241[12] = state[12];
   out_8951708599628450241[13] = state[13];
   out_8951708599628450241[14] = state[14];
   out_8951708599628450241[15] = state[15];
   out_8951708599628450241[16] = state[16];
   out_8951708599628450241[17] = state[17];
}
void F_fun(double *state, double dt, double *out_5452738059684803999) {
   out_5452738059684803999[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5452738059684803999[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5452738059684803999[2] = 0;
   out_5452738059684803999[3] = 0;
   out_5452738059684803999[4] = 0;
   out_5452738059684803999[5] = 0;
   out_5452738059684803999[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5452738059684803999[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5452738059684803999[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5452738059684803999[9] = 0;
   out_5452738059684803999[10] = 0;
   out_5452738059684803999[11] = 0;
   out_5452738059684803999[12] = 0;
   out_5452738059684803999[13] = 0;
   out_5452738059684803999[14] = 0;
   out_5452738059684803999[15] = 0;
   out_5452738059684803999[16] = 0;
   out_5452738059684803999[17] = 0;
   out_5452738059684803999[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5452738059684803999[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5452738059684803999[20] = 0;
   out_5452738059684803999[21] = 0;
   out_5452738059684803999[22] = 0;
   out_5452738059684803999[23] = 0;
   out_5452738059684803999[24] = 0;
   out_5452738059684803999[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5452738059684803999[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5452738059684803999[27] = 0;
   out_5452738059684803999[28] = 0;
   out_5452738059684803999[29] = 0;
   out_5452738059684803999[30] = 0;
   out_5452738059684803999[31] = 0;
   out_5452738059684803999[32] = 0;
   out_5452738059684803999[33] = 0;
   out_5452738059684803999[34] = 0;
   out_5452738059684803999[35] = 0;
   out_5452738059684803999[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5452738059684803999[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5452738059684803999[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5452738059684803999[39] = 0;
   out_5452738059684803999[40] = 0;
   out_5452738059684803999[41] = 0;
   out_5452738059684803999[42] = 0;
   out_5452738059684803999[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5452738059684803999[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5452738059684803999[45] = 0;
   out_5452738059684803999[46] = 0;
   out_5452738059684803999[47] = 0;
   out_5452738059684803999[48] = 0;
   out_5452738059684803999[49] = 0;
   out_5452738059684803999[50] = 0;
   out_5452738059684803999[51] = 0;
   out_5452738059684803999[52] = 0;
   out_5452738059684803999[53] = 0;
   out_5452738059684803999[54] = 0;
   out_5452738059684803999[55] = 0;
   out_5452738059684803999[56] = 0;
   out_5452738059684803999[57] = 1;
   out_5452738059684803999[58] = 0;
   out_5452738059684803999[59] = 0;
   out_5452738059684803999[60] = 0;
   out_5452738059684803999[61] = 0;
   out_5452738059684803999[62] = 0;
   out_5452738059684803999[63] = 0;
   out_5452738059684803999[64] = 0;
   out_5452738059684803999[65] = 0;
   out_5452738059684803999[66] = dt;
   out_5452738059684803999[67] = 0;
   out_5452738059684803999[68] = 0;
   out_5452738059684803999[69] = 0;
   out_5452738059684803999[70] = 0;
   out_5452738059684803999[71] = 0;
   out_5452738059684803999[72] = 0;
   out_5452738059684803999[73] = 0;
   out_5452738059684803999[74] = 0;
   out_5452738059684803999[75] = 0;
   out_5452738059684803999[76] = 1;
   out_5452738059684803999[77] = 0;
   out_5452738059684803999[78] = 0;
   out_5452738059684803999[79] = 0;
   out_5452738059684803999[80] = 0;
   out_5452738059684803999[81] = 0;
   out_5452738059684803999[82] = 0;
   out_5452738059684803999[83] = 0;
   out_5452738059684803999[84] = 0;
   out_5452738059684803999[85] = dt;
   out_5452738059684803999[86] = 0;
   out_5452738059684803999[87] = 0;
   out_5452738059684803999[88] = 0;
   out_5452738059684803999[89] = 0;
   out_5452738059684803999[90] = 0;
   out_5452738059684803999[91] = 0;
   out_5452738059684803999[92] = 0;
   out_5452738059684803999[93] = 0;
   out_5452738059684803999[94] = 0;
   out_5452738059684803999[95] = 1;
   out_5452738059684803999[96] = 0;
   out_5452738059684803999[97] = 0;
   out_5452738059684803999[98] = 0;
   out_5452738059684803999[99] = 0;
   out_5452738059684803999[100] = 0;
   out_5452738059684803999[101] = 0;
   out_5452738059684803999[102] = 0;
   out_5452738059684803999[103] = 0;
   out_5452738059684803999[104] = dt;
   out_5452738059684803999[105] = 0;
   out_5452738059684803999[106] = 0;
   out_5452738059684803999[107] = 0;
   out_5452738059684803999[108] = 0;
   out_5452738059684803999[109] = 0;
   out_5452738059684803999[110] = 0;
   out_5452738059684803999[111] = 0;
   out_5452738059684803999[112] = 0;
   out_5452738059684803999[113] = 0;
   out_5452738059684803999[114] = 1;
   out_5452738059684803999[115] = 0;
   out_5452738059684803999[116] = 0;
   out_5452738059684803999[117] = 0;
   out_5452738059684803999[118] = 0;
   out_5452738059684803999[119] = 0;
   out_5452738059684803999[120] = 0;
   out_5452738059684803999[121] = 0;
   out_5452738059684803999[122] = 0;
   out_5452738059684803999[123] = 0;
   out_5452738059684803999[124] = 0;
   out_5452738059684803999[125] = 0;
   out_5452738059684803999[126] = 0;
   out_5452738059684803999[127] = 0;
   out_5452738059684803999[128] = 0;
   out_5452738059684803999[129] = 0;
   out_5452738059684803999[130] = 0;
   out_5452738059684803999[131] = 0;
   out_5452738059684803999[132] = 0;
   out_5452738059684803999[133] = 1;
   out_5452738059684803999[134] = 0;
   out_5452738059684803999[135] = 0;
   out_5452738059684803999[136] = 0;
   out_5452738059684803999[137] = 0;
   out_5452738059684803999[138] = 0;
   out_5452738059684803999[139] = 0;
   out_5452738059684803999[140] = 0;
   out_5452738059684803999[141] = 0;
   out_5452738059684803999[142] = 0;
   out_5452738059684803999[143] = 0;
   out_5452738059684803999[144] = 0;
   out_5452738059684803999[145] = 0;
   out_5452738059684803999[146] = 0;
   out_5452738059684803999[147] = 0;
   out_5452738059684803999[148] = 0;
   out_5452738059684803999[149] = 0;
   out_5452738059684803999[150] = 0;
   out_5452738059684803999[151] = 0;
   out_5452738059684803999[152] = 1;
   out_5452738059684803999[153] = 0;
   out_5452738059684803999[154] = 0;
   out_5452738059684803999[155] = 0;
   out_5452738059684803999[156] = 0;
   out_5452738059684803999[157] = 0;
   out_5452738059684803999[158] = 0;
   out_5452738059684803999[159] = 0;
   out_5452738059684803999[160] = 0;
   out_5452738059684803999[161] = 0;
   out_5452738059684803999[162] = 0;
   out_5452738059684803999[163] = 0;
   out_5452738059684803999[164] = 0;
   out_5452738059684803999[165] = 0;
   out_5452738059684803999[166] = 0;
   out_5452738059684803999[167] = 0;
   out_5452738059684803999[168] = 0;
   out_5452738059684803999[169] = 0;
   out_5452738059684803999[170] = 0;
   out_5452738059684803999[171] = 1;
   out_5452738059684803999[172] = 0;
   out_5452738059684803999[173] = 0;
   out_5452738059684803999[174] = 0;
   out_5452738059684803999[175] = 0;
   out_5452738059684803999[176] = 0;
   out_5452738059684803999[177] = 0;
   out_5452738059684803999[178] = 0;
   out_5452738059684803999[179] = 0;
   out_5452738059684803999[180] = 0;
   out_5452738059684803999[181] = 0;
   out_5452738059684803999[182] = 0;
   out_5452738059684803999[183] = 0;
   out_5452738059684803999[184] = 0;
   out_5452738059684803999[185] = 0;
   out_5452738059684803999[186] = 0;
   out_5452738059684803999[187] = 0;
   out_5452738059684803999[188] = 0;
   out_5452738059684803999[189] = 0;
   out_5452738059684803999[190] = 1;
   out_5452738059684803999[191] = 0;
   out_5452738059684803999[192] = 0;
   out_5452738059684803999[193] = 0;
   out_5452738059684803999[194] = 0;
   out_5452738059684803999[195] = 0;
   out_5452738059684803999[196] = 0;
   out_5452738059684803999[197] = 0;
   out_5452738059684803999[198] = 0;
   out_5452738059684803999[199] = 0;
   out_5452738059684803999[200] = 0;
   out_5452738059684803999[201] = 0;
   out_5452738059684803999[202] = 0;
   out_5452738059684803999[203] = 0;
   out_5452738059684803999[204] = 0;
   out_5452738059684803999[205] = 0;
   out_5452738059684803999[206] = 0;
   out_5452738059684803999[207] = 0;
   out_5452738059684803999[208] = 0;
   out_5452738059684803999[209] = 1;
   out_5452738059684803999[210] = 0;
   out_5452738059684803999[211] = 0;
   out_5452738059684803999[212] = 0;
   out_5452738059684803999[213] = 0;
   out_5452738059684803999[214] = 0;
   out_5452738059684803999[215] = 0;
   out_5452738059684803999[216] = 0;
   out_5452738059684803999[217] = 0;
   out_5452738059684803999[218] = 0;
   out_5452738059684803999[219] = 0;
   out_5452738059684803999[220] = 0;
   out_5452738059684803999[221] = 0;
   out_5452738059684803999[222] = 0;
   out_5452738059684803999[223] = 0;
   out_5452738059684803999[224] = 0;
   out_5452738059684803999[225] = 0;
   out_5452738059684803999[226] = 0;
   out_5452738059684803999[227] = 0;
   out_5452738059684803999[228] = 1;
   out_5452738059684803999[229] = 0;
   out_5452738059684803999[230] = 0;
   out_5452738059684803999[231] = 0;
   out_5452738059684803999[232] = 0;
   out_5452738059684803999[233] = 0;
   out_5452738059684803999[234] = 0;
   out_5452738059684803999[235] = 0;
   out_5452738059684803999[236] = 0;
   out_5452738059684803999[237] = 0;
   out_5452738059684803999[238] = 0;
   out_5452738059684803999[239] = 0;
   out_5452738059684803999[240] = 0;
   out_5452738059684803999[241] = 0;
   out_5452738059684803999[242] = 0;
   out_5452738059684803999[243] = 0;
   out_5452738059684803999[244] = 0;
   out_5452738059684803999[245] = 0;
   out_5452738059684803999[246] = 0;
   out_5452738059684803999[247] = 1;
   out_5452738059684803999[248] = 0;
   out_5452738059684803999[249] = 0;
   out_5452738059684803999[250] = 0;
   out_5452738059684803999[251] = 0;
   out_5452738059684803999[252] = 0;
   out_5452738059684803999[253] = 0;
   out_5452738059684803999[254] = 0;
   out_5452738059684803999[255] = 0;
   out_5452738059684803999[256] = 0;
   out_5452738059684803999[257] = 0;
   out_5452738059684803999[258] = 0;
   out_5452738059684803999[259] = 0;
   out_5452738059684803999[260] = 0;
   out_5452738059684803999[261] = 0;
   out_5452738059684803999[262] = 0;
   out_5452738059684803999[263] = 0;
   out_5452738059684803999[264] = 0;
   out_5452738059684803999[265] = 0;
   out_5452738059684803999[266] = 1;
   out_5452738059684803999[267] = 0;
   out_5452738059684803999[268] = 0;
   out_5452738059684803999[269] = 0;
   out_5452738059684803999[270] = 0;
   out_5452738059684803999[271] = 0;
   out_5452738059684803999[272] = 0;
   out_5452738059684803999[273] = 0;
   out_5452738059684803999[274] = 0;
   out_5452738059684803999[275] = 0;
   out_5452738059684803999[276] = 0;
   out_5452738059684803999[277] = 0;
   out_5452738059684803999[278] = 0;
   out_5452738059684803999[279] = 0;
   out_5452738059684803999[280] = 0;
   out_5452738059684803999[281] = 0;
   out_5452738059684803999[282] = 0;
   out_5452738059684803999[283] = 0;
   out_5452738059684803999[284] = 0;
   out_5452738059684803999[285] = 1;
   out_5452738059684803999[286] = 0;
   out_5452738059684803999[287] = 0;
   out_5452738059684803999[288] = 0;
   out_5452738059684803999[289] = 0;
   out_5452738059684803999[290] = 0;
   out_5452738059684803999[291] = 0;
   out_5452738059684803999[292] = 0;
   out_5452738059684803999[293] = 0;
   out_5452738059684803999[294] = 0;
   out_5452738059684803999[295] = 0;
   out_5452738059684803999[296] = 0;
   out_5452738059684803999[297] = 0;
   out_5452738059684803999[298] = 0;
   out_5452738059684803999[299] = 0;
   out_5452738059684803999[300] = 0;
   out_5452738059684803999[301] = 0;
   out_5452738059684803999[302] = 0;
   out_5452738059684803999[303] = 0;
   out_5452738059684803999[304] = 1;
   out_5452738059684803999[305] = 0;
   out_5452738059684803999[306] = 0;
   out_5452738059684803999[307] = 0;
   out_5452738059684803999[308] = 0;
   out_5452738059684803999[309] = 0;
   out_5452738059684803999[310] = 0;
   out_5452738059684803999[311] = 0;
   out_5452738059684803999[312] = 0;
   out_5452738059684803999[313] = 0;
   out_5452738059684803999[314] = 0;
   out_5452738059684803999[315] = 0;
   out_5452738059684803999[316] = 0;
   out_5452738059684803999[317] = 0;
   out_5452738059684803999[318] = 0;
   out_5452738059684803999[319] = 0;
   out_5452738059684803999[320] = 0;
   out_5452738059684803999[321] = 0;
   out_5452738059684803999[322] = 0;
   out_5452738059684803999[323] = 1;
}
void h_4(double *state, double *unused, double *out_8005102939569877029) {
   out_8005102939569877029[0] = state[6] + state[9];
   out_8005102939569877029[1] = state[7] + state[10];
   out_8005102939569877029[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_2527643820810860142) {
   out_2527643820810860142[0] = 0;
   out_2527643820810860142[1] = 0;
   out_2527643820810860142[2] = 0;
   out_2527643820810860142[3] = 0;
   out_2527643820810860142[4] = 0;
   out_2527643820810860142[5] = 0;
   out_2527643820810860142[6] = 1;
   out_2527643820810860142[7] = 0;
   out_2527643820810860142[8] = 0;
   out_2527643820810860142[9] = 1;
   out_2527643820810860142[10] = 0;
   out_2527643820810860142[11] = 0;
   out_2527643820810860142[12] = 0;
   out_2527643820810860142[13] = 0;
   out_2527643820810860142[14] = 0;
   out_2527643820810860142[15] = 0;
   out_2527643820810860142[16] = 0;
   out_2527643820810860142[17] = 0;
   out_2527643820810860142[18] = 0;
   out_2527643820810860142[19] = 0;
   out_2527643820810860142[20] = 0;
   out_2527643820810860142[21] = 0;
   out_2527643820810860142[22] = 0;
   out_2527643820810860142[23] = 0;
   out_2527643820810860142[24] = 0;
   out_2527643820810860142[25] = 1;
   out_2527643820810860142[26] = 0;
   out_2527643820810860142[27] = 0;
   out_2527643820810860142[28] = 1;
   out_2527643820810860142[29] = 0;
   out_2527643820810860142[30] = 0;
   out_2527643820810860142[31] = 0;
   out_2527643820810860142[32] = 0;
   out_2527643820810860142[33] = 0;
   out_2527643820810860142[34] = 0;
   out_2527643820810860142[35] = 0;
   out_2527643820810860142[36] = 0;
   out_2527643820810860142[37] = 0;
   out_2527643820810860142[38] = 0;
   out_2527643820810860142[39] = 0;
   out_2527643820810860142[40] = 0;
   out_2527643820810860142[41] = 0;
   out_2527643820810860142[42] = 0;
   out_2527643820810860142[43] = 0;
   out_2527643820810860142[44] = 1;
   out_2527643820810860142[45] = 0;
   out_2527643820810860142[46] = 0;
   out_2527643820810860142[47] = 1;
   out_2527643820810860142[48] = 0;
   out_2527643820810860142[49] = 0;
   out_2527643820810860142[50] = 0;
   out_2527643820810860142[51] = 0;
   out_2527643820810860142[52] = 0;
   out_2527643820810860142[53] = 0;
}
void h_10(double *state, double *unused, double *out_4849352402101458769) {
   out_4849352402101458769[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_4849352402101458769[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_4849352402101458769[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_7649238202937381529) {
   out_7649238202937381529[0] = 0;
   out_7649238202937381529[1] = 9.8100000000000005*cos(state[1]);
   out_7649238202937381529[2] = 0;
   out_7649238202937381529[3] = 0;
   out_7649238202937381529[4] = -state[8];
   out_7649238202937381529[5] = state[7];
   out_7649238202937381529[6] = 0;
   out_7649238202937381529[7] = state[5];
   out_7649238202937381529[8] = -state[4];
   out_7649238202937381529[9] = 0;
   out_7649238202937381529[10] = 0;
   out_7649238202937381529[11] = 0;
   out_7649238202937381529[12] = 1;
   out_7649238202937381529[13] = 0;
   out_7649238202937381529[14] = 0;
   out_7649238202937381529[15] = 1;
   out_7649238202937381529[16] = 0;
   out_7649238202937381529[17] = 0;
   out_7649238202937381529[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_7649238202937381529[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_7649238202937381529[20] = 0;
   out_7649238202937381529[21] = state[8];
   out_7649238202937381529[22] = 0;
   out_7649238202937381529[23] = -state[6];
   out_7649238202937381529[24] = -state[5];
   out_7649238202937381529[25] = 0;
   out_7649238202937381529[26] = state[3];
   out_7649238202937381529[27] = 0;
   out_7649238202937381529[28] = 0;
   out_7649238202937381529[29] = 0;
   out_7649238202937381529[30] = 0;
   out_7649238202937381529[31] = 1;
   out_7649238202937381529[32] = 0;
   out_7649238202937381529[33] = 0;
   out_7649238202937381529[34] = 1;
   out_7649238202937381529[35] = 0;
   out_7649238202937381529[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_7649238202937381529[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_7649238202937381529[38] = 0;
   out_7649238202937381529[39] = -state[7];
   out_7649238202937381529[40] = state[6];
   out_7649238202937381529[41] = 0;
   out_7649238202937381529[42] = state[4];
   out_7649238202937381529[43] = -state[3];
   out_7649238202937381529[44] = 0;
   out_7649238202937381529[45] = 0;
   out_7649238202937381529[46] = 0;
   out_7649238202937381529[47] = 0;
   out_7649238202937381529[48] = 0;
   out_7649238202937381529[49] = 0;
   out_7649238202937381529[50] = 1;
   out_7649238202937381529[51] = 0;
   out_7649238202937381529[52] = 0;
   out_7649238202937381529[53] = 1;
}
void h_13(double *state, double *unused, double *out_296622135066426403) {
   out_296622135066426403[0] = state[3];
   out_296622135066426403[1] = state[4];
   out_296622135066426403[2] = state[5];
}
void H_13(double *state, double *unused, double *out_5739917646143192943) {
   out_5739917646143192943[0] = 0;
   out_5739917646143192943[1] = 0;
   out_5739917646143192943[2] = 0;
   out_5739917646143192943[3] = 1;
   out_5739917646143192943[4] = 0;
   out_5739917646143192943[5] = 0;
   out_5739917646143192943[6] = 0;
   out_5739917646143192943[7] = 0;
   out_5739917646143192943[8] = 0;
   out_5739917646143192943[9] = 0;
   out_5739917646143192943[10] = 0;
   out_5739917646143192943[11] = 0;
   out_5739917646143192943[12] = 0;
   out_5739917646143192943[13] = 0;
   out_5739917646143192943[14] = 0;
   out_5739917646143192943[15] = 0;
   out_5739917646143192943[16] = 0;
   out_5739917646143192943[17] = 0;
   out_5739917646143192943[18] = 0;
   out_5739917646143192943[19] = 0;
   out_5739917646143192943[20] = 0;
   out_5739917646143192943[21] = 0;
   out_5739917646143192943[22] = 1;
   out_5739917646143192943[23] = 0;
   out_5739917646143192943[24] = 0;
   out_5739917646143192943[25] = 0;
   out_5739917646143192943[26] = 0;
   out_5739917646143192943[27] = 0;
   out_5739917646143192943[28] = 0;
   out_5739917646143192943[29] = 0;
   out_5739917646143192943[30] = 0;
   out_5739917646143192943[31] = 0;
   out_5739917646143192943[32] = 0;
   out_5739917646143192943[33] = 0;
   out_5739917646143192943[34] = 0;
   out_5739917646143192943[35] = 0;
   out_5739917646143192943[36] = 0;
   out_5739917646143192943[37] = 0;
   out_5739917646143192943[38] = 0;
   out_5739917646143192943[39] = 0;
   out_5739917646143192943[40] = 0;
   out_5739917646143192943[41] = 1;
   out_5739917646143192943[42] = 0;
   out_5739917646143192943[43] = 0;
   out_5739917646143192943[44] = 0;
   out_5739917646143192943[45] = 0;
   out_5739917646143192943[46] = 0;
   out_5739917646143192943[47] = 0;
   out_5739917646143192943[48] = 0;
   out_5739917646143192943[49] = 0;
   out_5739917646143192943[50] = 0;
   out_5739917646143192943[51] = 0;
   out_5739917646143192943[52] = 0;
   out_5739917646143192943[53] = 0;
}
void h_14(double *state, double *unused, double *out_4062246725477151967) {
   out_4062246725477151967[0] = state[6];
   out_4062246725477151967[1] = state[7];
   out_4062246725477151967[2] = state[8];
}
void H_14(double *state, double *unused, double *out_6490884677150344671) {
   out_6490884677150344671[0] = 0;
   out_6490884677150344671[1] = 0;
   out_6490884677150344671[2] = 0;
   out_6490884677150344671[3] = 0;
   out_6490884677150344671[4] = 0;
   out_6490884677150344671[5] = 0;
   out_6490884677150344671[6] = 1;
   out_6490884677150344671[7] = 0;
   out_6490884677150344671[8] = 0;
   out_6490884677150344671[9] = 0;
   out_6490884677150344671[10] = 0;
   out_6490884677150344671[11] = 0;
   out_6490884677150344671[12] = 0;
   out_6490884677150344671[13] = 0;
   out_6490884677150344671[14] = 0;
   out_6490884677150344671[15] = 0;
   out_6490884677150344671[16] = 0;
   out_6490884677150344671[17] = 0;
   out_6490884677150344671[18] = 0;
   out_6490884677150344671[19] = 0;
   out_6490884677150344671[20] = 0;
   out_6490884677150344671[21] = 0;
   out_6490884677150344671[22] = 0;
   out_6490884677150344671[23] = 0;
   out_6490884677150344671[24] = 0;
   out_6490884677150344671[25] = 1;
   out_6490884677150344671[26] = 0;
   out_6490884677150344671[27] = 0;
   out_6490884677150344671[28] = 0;
   out_6490884677150344671[29] = 0;
   out_6490884677150344671[30] = 0;
   out_6490884677150344671[31] = 0;
   out_6490884677150344671[32] = 0;
   out_6490884677150344671[33] = 0;
   out_6490884677150344671[34] = 0;
   out_6490884677150344671[35] = 0;
   out_6490884677150344671[36] = 0;
   out_6490884677150344671[37] = 0;
   out_6490884677150344671[38] = 0;
   out_6490884677150344671[39] = 0;
   out_6490884677150344671[40] = 0;
   out_6490884677150344671[41] = 0;
   out_6490884677150344671[42] = 0;
   out_6490884677150344671[43] = 0;
   out_6490884677150344671[44] = 1;
   out_6490884677150344671[45] = 0;
   out_6490884677150344671[46] = 0;
   out_6490884677150344671[47] = 0;
   out_6490884677150344671[48] = 0;
   out_6490884677150344671[49] = 0;
   out_6490884677150344671[50] = 0;
   out_6490884677150344671[51] = 0;
   out_6490884677150344671[52] = 0;
   out_6490884677150344671[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_1628795330731185778) {
  err_fun(nom_x, delta_x, out_1628795330731185778);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7715075147037496725) {
  inv_err_fun(nom_x, true_x, out_7715075147037496725);
}
void pose_H_mod_fun(double *state, double *out_1329696338927962038) {
  H_mod_fun(state, out_1329696338927962038);
}
void pose_f_fun(double *state, double dt, double *out_8951708599628450241) {
  f_fun(state,  dt, out_8951708599628450241);
}
void pose_F_fun(double *state, double dt, double *out_5452738059684803999) {
  F_fun(state,  dt, out_5452738059684803999);
}
void pose_h_4(double *state, double *unused, double *out_8005102939569877029) {
  h_4(state, unused, out_8005102939569877029);
}
void pose_H_4(double *state, double *unused, double *out_2527643820810860142) {
  H_4(state, unused, out_2527643820810860142);
}
void pose_h_10(double *state, double *unused, double *out_4849352402101458769) {
  h_10(state, unused, out_4849352402101458769);
}
void pose_H_10(double *state, double *unused, double *out_7649238202937381529) {
  H_10(state, unused, out_7649238202937381529);
}
void pose_h_13(double *state, double *unused, double *out_296622135066426403) {
  h_13(state, unused, out_296622135066426403);
}
void pose_H_13(double *state, double *unused, double *out_5739917646143192943) {
  H_13(state, unused, out_5739917646143192943);
}
void pose_h_14(double *state, double *unused, double *out_4062246725477151967) {
  h_14(state, unused, out_4062246725477151967);
}
void pose_H_14(double *state, double *unused, double *out_6490884677150344671) {
  H_14(state, unused, out_6490884677150344671);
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
