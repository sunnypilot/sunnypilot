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
void err_fun(double *nom_x, double *delta_x, double *out_4824481475817153653) {
   out_4824481475817153653[0] = delta_x[0] + nom_x[0];
   out_4824481475817153653[1] = delta_x[1] + nom_x[1];
   out_4824481475817153653[2] = delta_x[2] + nom_x[2];
   out_4824481475817153653[3] = delta_x[3] + nom_x[3];
   out_4824481475817153653[4] = delta_x[4] + nom_x[4];
   out_4824481475817153653[5] = delta_x[5] + nom_x[5];
   out_4824481475817153653[6] = delta_x[6] + nom_x[6];
   out_4824481475817153653[7] = delta_x[7] + nom_x[7];
   out_4824481475817153653[8] = delta_x[8] + nom_x[8];
   out_4824481475817153653[9] = delta_x[9] + nom_x[9];
   out_4824481475817153653[10] = delta_x[10] + nom_x[10];
   out_4824481475817153653[11] = delta_x[11] + nom_x[11];
   out_4824481475817153653[12] = delta_x[12] + nom_x[12];
   out_4824481475817153653[13] = delta_x[13] + nom_x[13];
   out_4824481475817153653[14] = delta_x[14] + nom_x[14];
   out_4824481475817153653[15] = delta_x[15] + nom_x[15];
   out_4824481475817153653[16] = delta_x[16] + nom_x[16];
   out_4824481475817153653[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_1286600035405986673) {
   out_1286600035405986673[0] = -nom_x[0] + true_x[0];
   out_1286600035405986673[1] = -nom_x[1] + true_x[1];
   out_1286600035405986673[2] = -nom_x[2] + true_x[2];
   out_1286600035405986673[3] = -nom_x[3] + true_x[3];
   out_1286600035405986673[4] = -nom_x[4] + true_x[4];
   out_1286600035405986673[5] = -nom_x[5] + true_x[5];
   out_1286600035405986673[6] = -nom_x[6] + true_x[6];
   out_1286600035405986673[7] = -nom_x[7] + true_x[7];
   out_1286600035405986673[8] = -nom_x[8] + true_x[8];
   out_1286600035405986673[9] = -nom_x[9] + true_x[9];
   out_1286600035405986673[10] = -nom_x[10] + true_x[10];
   out_1286600035405986673[11] = -nom_x[11] + true_x[11];
   out_1286600035405986673[12] = -nom_x[12] + true_x[12];
   out_1286600035405986673[13] = -nom_x[13] + true_x[13];
   out_1286600035405986673[14] = -nom_x[14] + true_x[14];
   out_1286600035405986673[15] = -nom_x[15] + true_x[15];
   out_1286600035405986673[16] = -nom_x[16] + true_x[16];
   out_1286600035405986673[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_6987434529857344309) {
   out_6987434529857344309[0] = 1.0;
   out_6987434529857344309[1] = 0.0;
   out_6987434529857344309[2] = 0.0;
   out_6987434529857344309[3] = 0.0;
   out_6987434529857344309[4] = 0.0;
   out_6987434529857344309[5] = 0.0;
   out_6987434529857344309[6] = 0.0;
   out_6987434529857344309[7] = 0.0;
   out_6987434529857344309[8] = 0.0;
   out_6987434529857344309[9] = 0.0;
   out_6987434529857344309[10] = 0.0;
   out_6987434529857344309[11] = 0.0;
   out_6987434529857344309[12] = 0.0;
   out_6987434529857344309[13] = 0.0;
   out_6987434529857344309[14] = 0.0;
   out_6987434529857344309[15] = 0.0;
   out_6987434529857344309[16] = 0.0;
   out_6987434529857344309[17] = 0.0;
   out_6987434529857344309[18] = 0.0;
   out_6987434529857344309[19] = 1.0;
   out_6987434529857344309[20] = 0.0;
   out_6987434529857344309[21] = 0.0;
   out_6987434529857344309[22] = 0.0;
   out_6987434529857344309[23] = 0.0;
   out_6987434529857344309[24] = 0.0;
   out_6987434529857344309[25] = 0.0;
   out_6987434529857344309[26] = 0.0;
   out_6987434529857344309[27] = 0.0;
   out_6987434529857344309[28] = 0.0;
   out_6987434529857344309[29] = 0.0;
   out_6987434529857344309[30] = 0.0;
   out_6987434529857344309[31] = 0.0;
   out_6987434529857344309[32] = 0.0;
   out_6987434529857344309[33] = 0.0;
   out_6987434529857344309[34] = 0.0;
   out_6987434529857344309[35] = 0.0;
   out_6987434529857344309[36] = 0.0;
   out_6987434529857344309[37] = 0.0;
   out_6987434529857344309[38] = 1.0;
   out_6987434529857344309[39] = 0.0;
   out_6987434529857344309[40] = 0.0;
   out_6987434529857344309[41] = 0.0;
   out_6987434529857344309[42] = 0.0;
   out_6987434529857344309[43] = 0.0;
   out_6987434529857344309[44] = 0.0;
   out_6987434529857344309[45] = 0.0;
   out_6987434529857344309[46] = 0.0;
   out_6987434529857344309[47] = 0.0;
   out_6987434529857344309[48] = 0.0;
   out_6987434529857344309[49] = 0.0;
   out_6987434529857344309[50] = 0.0;
   out_6987434529857344309[51] = 0.0;
   out_6987434529857344309[52] = 0.0;
   out_6987434529857344309[53] = 0.0;
   out_6987434529857344309[54] = 0.0;
   out_6987434529857344309[55] = 0.0;
   out_6987434529857344309[56] = 0.0;
   out_6987434529857344309[57] = 1.0;
   out_6987434529857344309[58] = 0.0;
   out_6987434529857344309[59] = 0.0;
   out_6987434529857344309[60] = 0.0;
   out_6987434529857344309[61] = 0.0;
   out_6987434529857344309[62] = 0.0;
   out_6987434529857344309[63] = 0.0;
   out_6987434529857344309[64] = 0.0;
   out_6987434529857344309[65] = 0.0;
   out_6987434529857344309[66] = 0.0;
   out_6987434529857344309[67] = 0.0;
   out_6987434529857344309[68] = 0.0;
   out_6987434529857344309[69] = 0.0;
   out_6987434529857344309[70] = 0.0;
   out_6987434529857344309[71] = 0.0;
   out_6987434529857344309[72] = 0.0;
   out_6987434529857344309[73] = 0.0;
   out_6987434529857344309[74] = 0.0;
   out_6987434529857344309[75] = 0.0;
   out_6987434529857344309[76] = 1.0;
   out_6987434529857344309[77] = 0.0;
   out_6987434529857344309[78] = 0.0;
   out_6987434529857344309[79] = 0.0;
   out_6987434529857344309[80] = 0.0;
   out_6987434529857344309[81] = 0.0;
   out_6987434529857344309[82] = 0.0;
   out_6987434529857344309[83] = 0.0;
   out_6987434529857344309[84] = 0.0;
   out_6987434529857344309[85] = 0.0;
   out_6987434529857344309[86] = 0.0;
   out_6987434529857344309[87] = 0.0;
   out_6987434529857344309[88] = 0.0;
   out_6987434529857344309[89] = 0.0;
   out_6987434529857344309[90] = 0.0;
   out_6987434529857344309[91] = 0.0;
   out_6987434529857344309[92] = 0.0;
   out_6987434529857344309[93] = 0.0;
   out_6987434529857344309[94] = 0.0;
   out_6987434529857344309[95] = 1.0;
   out_6987434529857344309[96] = 0.0;
   out_6987434529857344309[97] = 0.0;
   out_6987434529857344309[98] = 0.0;
   out_6987434529857344309[99] = 0.0;
   out_6987434529857344309[100] = 0.0;
   out_6987434529857344309[101] = 0.0;
   out_6987434529857344309[102] = 0.0;
   out_6987434529857344309[103] = 0.0;
   out_6987434529857344309[104] = 0.0;
   out_6987434529857344309[105] = 0.0;
   out_6987434529857344309[106] = 0.0;
   out_6987434529857344309[107] = 0.0;
   out_6987434529857344309[108] = 0.0;
   out_6987434529857344309[109] = 0.0;
   out_6987434529857344309[110] = 0.0;
   out_6987434529857344309[111] = 0.0;
   out_6987434529857344309[112] = 0.0;
   out_6987434529857344309[113] = 0.0;
   out_6987434529857344309[114] = 1.0;
   out_6987434529857344309[115] = 0.0;
   out_6987434529857344309[116] = 0.0;
   out_6987434529857344309[117] = 0.0;
   out_6987434529857344309[118] = 0.0;
   out_6987434529857344309[119] = 0.0;
   out_6987434529857344309[120] = 0.0;
   out_6987434529857344309[121] = 0.0;
   out_6987434529857344309[122] = 0.0;
   out_6987434529857344309[123] = 0.0;
   out_6987434529857344309[124] = 0.0;
   out_6987434529857344309[125] = 0.0;
   out_6987434529857344309[126] = 0.0;
   out_6987434529857344309[127] = 0.0;
   out_6987434529857344309[128] = 0.0;
   out_6987434529857344309[129] = 0.0;
   out_6987434529857344309[130] = 0.0;
   out_6987434529857344309[131] = 0.0;
   out_6987434529857344309[132] = 0.0;
   out_6987434529857344309[133] = 1.0;
   out_6987434529857344309[134] = 0.0;
   out_6987434529857344309[135] = 0.0;
   out_6987434529857344309[136] = 0.0;
   out_6987434529857344309[137] = 0.0;
   out_6987434529857344309[138] = 0.0;
   out_6987434529857344309[139] = 0.0;
   out_6987434529857344309[140] = 0.0;
   out_6987434529857344309[141] = 0.0;
   out_6987434529857344309[142] = 0.0;
   out_6987434529857344309[143] = 0.0;
   out_6987434529857344309[144] = 0.0;
   out_6987434529857344309[145] = 0.0;
   out_6987434529857344309[146] = 0.0;
   out_6987434529857344309[147] = 0.0;
   out_6987434529857344309[148] = 0.0;
   out_6987434529857344309[149] = 0.0;
   out_6987434529857344309[150] = 0.0;
   out_6987434529857344309[151] = 0.0;
   out_6987434529857344309[152] = 1.0;
   out_6987434529857344309[153] = 0.0;
   out_6987434529857344309[154] = 0.0;
   out_6987434529857344309[155] = 0.0;
   out_6987434529857344309[156] = 0.0;
   out_6987434529857344309[157] = 0.0;
   out_6987434529857344309[158] = 0.0;
   out_6987434529857344309[159] = 0.0;
   out_6987434529857344309[160] = 0.0;
   out_6987434529857344309[161] = 0.0;
   out_6987434529857344309[162] = 0.0;
   out_6987434529857344309[163] = 0.0;
   out_6987434529857344309[164] = 0.0;
   out_6987434529857344309[165] = 0.0;
   out_6987434529857344309[166] = 0.0;
   out_6987434529857344309[167] = 0.0;
   out_6987434529857344309[168] = 0.0;
   out_6987434529857344309[169] = 0.0;
   out_6987434529857344309[170] = 0.0;
   out_6987434529857344309[171] = 1.0;
   out_6987434529857344309[172] = 0.0;
   out_6987434529857344309[173] = 0.0;
   out_6987434529857344309[174] = 0.0;
   out_6987434529857344309[175] = 0.0;
   out_6987434529857344309[176] = 0.0;
   out_6987434529857344309[177] = 0.0;
   out_6987434529857344309[178] = 0.0;
   out_6987434529857344309[179] = 0.0;
   out_6987434529857344309[180] = 0.0;
   out_6987434529857344309[181] = 0.0;
   out_6987434529857344309[182] = 0.0;
   out_6987434529857344309[183] = 0.0;
   out_6987434529857344309[184] = 0.0;
   out_6987434529857344309[185] = 0.0;
   out_6987434529857344309[186] = 0.0;
   out_6987434529857344309[187] = 0.0;
   out_6987434529857344309[188] = 0.0;
   out_6987434529857344309[189] = 0.0;
   out_6987434529857344309[190] = 1.0;
   out_6987434529857344309[191] = 0.0;
   out_6987434529857344309[192] = 0.0;
   out_6987434529857344309[193] = 0.0;
   out_6987434529857344309[194] = 0.0;
   out_6987434529857344309[195] = 0.0;
   out_6987434529857344309[196] = 0.0;
   out_6987434529857344309[197] = 0.0;
   out_6987434529857344309[198] = 0.0;
   out_6987434529857344309[199] = 0.0;
   out_6987434529857344309[200] = 0.0;
   out_6987434529857344309[201] = 0.0;
   out_6987434529857344309[202] = 0.0;
   out_6987434529857344309[203] = 0.0;
   out_6987434529857344309[204] = 0.0;
   out_6987434529857344309[205] = 0.0;
   out_6987434529857344309[206] = 0.0;
   out_6987434529857344309[207] = 0.0;
   out_6987434529857344309[208] = 0.0;
   out_6987434529857344309[209] = 1.0;
   out_6987434529857344309[210] = 0.0;
   out_6987434529857344309[211] = 0.0;
   out_6987434529857344309[212] = 0.0;
   out_6987434529857344309[213] = 0.0;
   out_6987434529857344309[214] = 0.0;
   out_6987434529857344309[215] = 0.0;
   out_6987434529857344309[216] = 0.0;
   out_6987434529857344309[217] = 0.0;
   out_6987434529857344309[218] = 0.0;
   out_6987434529857344309[219] = 0.0;
   out_6987434529857344309[220] = 0.0;
   out_6987434529857344309[221] = 0.0;
   out_6987434529857344309[222] = 0.0;
   out_6987434529857344309[223] = 0.0;
   out_6987434529857344309[224] = 0.0;
   out_6987434529857344309[225] = 0.0;
   out_6987434529857344309[226] = 0.0;
   out_6987434529857344309[227] = 0.0;
   out_6987434529857344309[228] = 1.0;
   out_6987434529857344309[229] = 0.0;
   out_6987434529857344309[230] = 0.0;
   out_6987434529857344309[231] = 0.0;
   out_6987434529857344309[232] = 0.0;
   out_6987434529857344309[233] = 0.0;
   out_6987434529857344309[234] = 0.0;
   out_6987434529857344309[235] = 0.0;
   out_6987434529857344309[236] = 0.0;
   out_6987434529857344309[237] = 0.0;
   out_6987434529857344309[238] = 0.0;
   out_6987434529857344309[239] = 0.0;
   out_6987434529857344309[240] = 0.0;
   out_6987434529857344309[241] = 0.0;
   out_6987434529857344309[242] = 0.0;
   out_6987434529857344309[243] = 0.0;
   out_6987434529857344309[244] = 0.0;
   out_6987434529857344309[245] = 0.0;
   out_6987434529857344309[246] = 0.0;
   out_6987434529857344309[247] = 1.0;
   out_6987434529857344309[248] = 0.0;
   out_6987434529857344309[249] = 0.0;
   out_6987434529857344309[250] = 0.0;
   out_6987434529857344309[251] = 0.0;
   out_6987434529857344309[252] = 0.0;
   out_6987434529857344309[253] = 0.0;
   out_6987434529857344309[254] = 0.0;
   out_6987434529857344309[255] = 0.0;
   out_6987434529857344309[256] = 0.0;
   out_6987434529857344309[257] = 0.0;
   out_6987434529857344309[258] = 0.0;
   out_6987434529857344309[259] = 0.0;
   out_6987434529857344309[260] = 0.0;
   out_6987434529857344309[261] = 0.0;
   out_6987434529857344309[262] = 0.0;
   out_6987434529857344309[263] = 0.0;
   out_6987434529857344309[264] = 0.0;
   out_6987434529857344309[265] = 0.0;
   out_6987434529857344309[266] = 1.0;
   out_6987434529857344309[267] = 0.0;
   out_6987434529857344309[268] = 0.0;
   out_6987434529857344309[269] = 0.0;
   out_6987434529857344309[270] = 0.0;
   out_6987434529857344309[271] = 0.0;
   out_6987434529857344309[272] = 0.0;
   out_6987434529857344309[273] = 0.0;
   out_6987434529857344309[274] = 0.0;
   out_6987434529857344309[275] = 0.0;
   out_6987434529857344309[276] = 0.0;
   out_6987434529857344309[277] = 0.0;
   out_6987434529857344309[278] = 0.0;
   out_6987434529857344309[279] = 0.0;
   out_6987434529857344309[280] = 0.0;
   out_6987434529857344309[281] = 0.0;
   out_6987434529857344309[282] = 0.0;
   out_6987434529857344309[283] = 0.0;
   out_6987434529857344309[284] = 0.0;
   out_6987434529857344309[285] = 1.0;
   out_6987434529857344309[286] = 0.0;
   out_6987434529857344309[287] = 0.0;
   out_6987434529857344309[288] = 0.0;
   out_6987434529857344309[289] = 0.0;
   out_6987434529857344309[290] = 0.0;
   out_6987434529857344309[291] = 0.0;
   out_6987434529857344309[292] = 0.0;
   out_6987434529857344309[293] = 0.0;
   out_6987434529857344309[294] = 0.0;
   out_6987434529857344309[295] = 0.0;
   out_6987434529857344309[296] = 0.0;
   out_6987434529857344309[297] = 0.0;
   out_6987434529857344309[298] = 0.0;
   out_6987434529857344309[299] = 0.0;
   out_6987434529857344309[300] = 0.0;
   out_6987434529857344309[301] = 0.0;
   out_6987434529857344309[302] = 0.0;
   out_6987434529857344309[303] = 0.0;
   out_6987434529857344309[304] = 1.0;
   out_6987434529857344309[305] = 0.0;
   out_6987434529857344309[306] = 0.0;
   out_6987434529857344309[307] = 0.0;
   out_6987434529857344309[308] = 0.0;
   out_6987434529857344309[309] = 0.0;
   out_6987434529857344309[310] = 0.0;
   out_6987434529857344309[311] = 0.0;
   out_6987434529857344309[312] = 0.0;
   out_6987434529857344309[313] = 0.0;
   out_6987434529857344309[314] = 0.0;
   out_6987434529857344309[315] = 0.0;
   out_6987434529857344309[316] = 0.0;
   out_6987434529857344309[317] = 0.0;
   out_6987434529857344309[318] = 0.0;
   out_6987434529857344309[319] = 0.0;
   out_6987434529857344309[320] = 0.0;
   out_6987434529857344309[321] = 0.0;
   out_6987434529857344309[322] = 0.0;
   out_6987434529857344309[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_4259310665075184561) {
   out_4259310665075184561[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_4259310665075184561[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_4259310665075184561[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_4259310665075184561[3] = dt*state[12] + state[3];
   out_4259310665075184561[4] = dt*state[13] + state[4];
   out_4259310665075184561[5] = dt*state[14] + state[5];
   out_4259310665075184561[6] = state[6];
   out_4259310665075184561[7] = state[7];
   out_4259310665075184561[8] = state[8];
   out_4259310665075184561[9] = state[9];
   out_4259310665075184561[10] = state[10];
   out_4259310665075184561[11] = state[11];
   out_4259310665075184561[12] = state[12];
   out_4259310665075184561[13] = state[13];
   out_4259310665075184561[14] = state[14];
   out_4259310665075184561[15] = state[15];
   out_4259310665075184561[16] = state[16];
   out_4259310665075184561[17] = state[17];
}
void F_fun(double *state, double dt, double *out_3717264788004737814) {
   out_3717264788004737814[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3717264788004737814[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3717264788004737814[2] = 0;
   out_3717264788004737814[3] = 0;
   out_3717264788004737814[4] = 0;
   out_3717264788004737814[5] = 0;
   out_3717264788004737814[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3717264788004737814[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3717264788004737814[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3717264788004737814[9] = 0;
   out_3717264788004737814[10] = 0;
   out_3717264788004737814[11] = 0;
   out_3717264788004737814[12] = 0;
   out_3717264788004737814[13] = 0;
   out_3717264788004737814[14] = 0;
   out_3717264788004737814[15] = 0;
   out_3717264788004737814[16] = 0;
   out_3717264788004737814[17] = 0;
   out_3717264788004737814[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3717264788004737814[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3717264788004737814[20] = 0;
   out_3717264788004737814[21] = 0;
   out_3717264788004737814[22] = 0;
   out_3717264788004737814[23] = 0;
   out_3717264788004737814[24] = 0;
   out_3717264788004737814[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3717264788004737814[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3717264788004737814[27] = 0;
   out_3717264788004737814[28] = 0;
   out_3717264788004737814[29] = 0;
   out_3717264788004737814[30] = 0;
   out_3717264788004737814[31] = 0;
   out_3717264788004737814[32] = 0;
   out_3717264788004737814[33] = 0;
   out_3717264788004737814[34] = 0;
   out_3717264788004737814[35] = 0;
   out_3717264788004737814[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3717264788004737814[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3717264788004737814[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3717264788004737814[39] = 0;
   out_3717264788004737814[40] = 0;
   out_3717264788004737814[41] = 0;
   out_3717264788004737814[42] = 0;
   out_3717264788004737814[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3717264788004737814[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3717264788004737814[45] = 0;
   out_3717264788004737814[46] = 0;
   out_3717264788004737814[47] = 0;
   out_3717264788004737814[48] = 0;
   out_3717264788004737814[49] = 0;
   out_3717264788004737814[50] = 0;
   out_3717264788004737814[51] = 0;
   out_3717264788004737814[52] = 0;
   out_3717264788004737814[53] = 0;
   out_3717264788004737814[54] = 0;
   out_3717264788004737814[55] = 0;
   out_3717264788004737814[56] = 0;
   out_3717264788004737814[57] = 1;
   out_3717264788004737814[58] = 0;
   out_3717264788004737814[59] = 0;
   out_3717264788004737814[60] = 0;
   out_3717264788004737814[61] = 0;
   out_3717264788004737814[62] = 0;
   out_3717264788004737814[63] = 0;
   out_3717264788004737814[64] = 0;
   out_3717264788004737814[65] = 0;
   out_3717264788004737814[66] = dt;
   out_3717264788004737814[67] = 0;
   out_3717264788004737814[68] = 0;
   out_3717264788004737814[69] = 0;
   out_3717264788004737814[70] = 0;
   out_3717264788004737814[71] = 0;
   out_3717264788004737814[72] = 0;
   out_3717264788004737814[73] = 0;
   out_3717264788004737814[74] = 0;
   out_3717264788004737814[75] = 0;
   out_3717264788004737814[76] = 1;
   out_3717264788004737814[77] = 0;
   out_3717264788004737814[78] = 0;
   out_3717264788004737814[79] = 0;
   out_3717264788004737814[80] = 0;
   out_3717264788004737814[81] = 0;
   out_3717264788004737814[82] = 0;
   out_3717264788004737814[83] = 0;
   out_3717264788004737814[84] = 0;
   out_3717264788004737814[85] = dt;
   out_3717264788004737814[86] = 0;
   out_3717264788004737814[87] = 0;
   out_3717264788004737814[88] = 0;
   out_3717264788004737814[89] = 0;
   out_3717264788004737814[90] = 0;
   out_3717264788004737814[91] = 0;
   out_3717264788004737814[92] = 0;
   out_3717264788004737814[93] = 0;
   out_3717264788004737814[94] = 0;
   out_3717264788004737814[95] = 1;
   out_3717264788004737814[96] = 0;
   out_3717264788004737814[97] = 0;
   out_3717264788004737814[98] = 0;
   out_3717264788004737814[99] = 0;
   out_3717264788004737814[100] = 0;
   out_3717264788004737814[101] = 0;
   out_3717264788004737814[102] = 0;
   out_3717264788004737814[103] = 0;
   out_3717264788004737814[104] = dt;
   out_3717264788004737814[105] = 0;
   out_3717264788004737814[106] = 0;
   out_3717264788004737814[107] = 0;
   out_3717264788004737814[108] = 0;
   out_3717264788004737814[109] = 0;
   out_3717264788004737814[110] = 0;
   out_3717264788004737814[111] = 0;
   out_3717264788004737814[112] = 0;
   out_3717264788004737814[113] = 0;
   out_3717264788004737814[114] = 1;
   out_3717264788004737814[115] = 0;
   out_3717264788004737814[116] = 0;
   out_3717264788004737814[117] = 0;
   out_3717264788004737814[118] = 0;
   out_3717264788004737814[119] = 0;
   out_3717264788004737814[120] = 0;
   out_3717264788004737814[121] = 0;
   out_3717264788004737814[122] = 0;
   out_3717264788004737814[123] = 0;
   out_3717264788004737814[124] = 0;
   out_3717264788004737814[125] = 0;
   out_3717264788004737814[126] = 0;
   out_3717264788004737814[127] = 0;
   out_3717264788004737814[128] = 0;
   out_3717264788004737814[129] = 0;
   out_3717264788004737814[130] = 0;
   out_3717264788004737814[131] = 0;
   out_3717264788004737814[132] = 0;
   out_3717264788004737814[133] = 1;
   out_3717264788004737814[134] = 0;
   out_3717264788004737814[135] = 0;
   out_3717264788004737814[136] = 0;
   out_3717264788004737814[137] = 0;
   out_3717264788004737814[138] = 0;
   out_3717264788004737814[139] = 0;
   out_3717264788004737814[140] = 0;
   out_3717264788004737814[141] = 0;
   out_3717264788004737814[142] = 0;
   out_3717264788004737814[143] = 0;
   out_3717264788004737814[144] = 0;
   out_3717264788004737814[145] = 0;
   out_3717264788004737814[146] = 0;
   out_3717264788004737814[147] = 0;
   out_3717264788004737814[148] = 0;
   out_3717264788004737814[149] = 0;
   out_3717264788004737814[150] = 0;
   out_3717264788004737814[151] = 0;
   out_3717264788004737814[152] = 1;
   out_3717264788004737814[153] = 0;
   out_3717264788004737814[154] = 0;
   out_3717264788004737814[155] = 0;
   out_3717264788004737814[156] = 0;
   out_3717264788004737814[157] = 0;
   out_3717264788004737814[158] = 0;
   out_3717264788004737814[159] = 0;
   out_3717264788004737814[160] = 0;
   out_3717264788004737814[161] = 0;
   out_3717264788004737814[162] = 0;
   out_3717264788004737814[163] = 0;
   out_3717264788004737814[164] = 0;
   out_3717264788004737814[165] = 0;
   out_3717264788004737814[166] = 0;
   out_3717264788004737814[167] = 0;
   out_3717264788004737814[168] = 0;
   out_3717264788004737814[169] = 0;
   out_3717264788004737814[170] = 0;
   out_3717264788004737814[171] = 1;
   out_3717264788004737814[172] = 0;
   out_3717264788004737814[173] = 0;
   out_3717264788004737814[174] = 0;
   out_3717264788004737814[175] = 0;
   out_3717264788004737814[176] = 0;
   out_3717264788004737814[177] = 0;
   out_3717264788004737814[178] = 0;
   out_3717264788004737814[179] = 0;
   out_3717264788004737814[180] = 0;
   out_3717264788004737814[181] = 0;
   out_3717264788004737814[182] = 0;
   out_3717264788004737814[183] = 0;
   out_3717264788004737814[184] = 0;
   out_3717264788004737814[185] = 0;
   out_3717264788004737814[186] = 0;
   out_3717264788004737814[187] = 0;
   out_3717264788004737814[188] = 0;
   out_3717264788004737814[189] = 0;
   out_3717264788004737814[190] = 1;
   out_3717264788004737814[191] = 0;
   out_3717264788004737814[192] = 0;
   out_3717264788004737814[193] = 0;
   out_3717264788004737814[194] = 0;
   out_3717264788004737814[195] = 0;
   out_3717264788004737814[196] = 0;
   out_3717264788004737814[197] = 0;
   out_3717264788004737814[198] = 0;
   out_3717264788004737814[199] = 0;
   out_3717264788004737814[200] = 0;
   out_3717264788004737814[201] = 0;
   out_3717264788004737814[202] = 0;
   out_3717264788004737814[203] = 0;
   out_3717264788004737814[204] = 0;
   out_3717264788004737814[205] = 0;
   out_3717264788004737814[206] = 0;
   out_3717264788004737814[207] = 0;
   out_3717264788004737814[208] = 0;
   out_3717264788004737814[209] = 1;
   out_3717264788004737814[210] = 0;
   out_3717264788004737814[211] = 0;
   out_3717264788004737814[212] = 0;
   out_3717264788004737814[213] = 0;
   out_3717264788004737814[214] = 0;
   out_3717264788004737814[215] = 0;
   out_3717264788004737814[216] = 0;
   out_3717264788004737814[217] = 0;
   out_3717264788004737814[218] = 0;
   out_3717264788004737814[219] = 0;
   out_3717264788004737814[220] = 0;
   out_3717264788004737814[221] = 0;
   out_3717264788004737814[222] = 0;
   out_3717264788004737814[223] = 0;
   out_3717264788004737814[224] = 0;
   out_3717264788004737814[225] = 0;
   out_3717264788004737814[226] = 0;
   out_3717264788004737814[227] = 0;
   out_3717264788004737814[228] = 1;
   out_3717264788004737814[229] = 0;
   out_3717264788004737814[230] = 0;
   out_3717264788004737814[231] = 0;
   out_3717264788004737814[232] = 0;
   out_3717264788004737814[233] = 0;
   out_3717264788004737814[234] = 0;
   out_3717264788004737814[235] = 0;
   out_3717264788004737814[236] = 0;
   out_3717264788004737814[237] = 0;
   out_3717264788004737814[238] = 0;
   out_3717264788004737814[239] = 0;
   out_3717264788004737814[240] = 0;
   out_3717264788004737814[241] = 0;
   out_3717264788004737814[242] = 0;
   out_3717264788004737814[243] = 0;
   out_3717264788004737814[244] = 0;
   out_3717264788004737814[245] = 0;
   out_3717264788004737814[246] = 0;
   out_3717264788004737814[247] = 1;
   out_3717264788004737814[248] = 0;
   out_3717264788004737814[249] = 0;
   out_3717264788004737814[250] = 0;
   out_3717264788004737814[251] = 0;
   out_3717264788004737814[252] = 0;
   out_3717264788004737814[253] = 0;
   out_3717264788004737814[254] = 0;
   out_3717264788004737814[255] = 0;
   out_3717264788004737814[256] = 0;
   out_3717264788004737814[257] = 0;
   out_3717264788004737814[258] = 0;
   out_3717264788004737814[259] = 0;
   out_3717264788004737814[260] = 0;
   out_3717264788004737814[261] = 0;
   out_3717264788004737814[262] = 0;
   out_3717264788004737814[263] = 0;
   out_3717264788004737814[264] = 0;
   out_3717264788004737814[265] = 0;
   out_3717264788004737814[266] = 1;
   out_3717264788004737814[267] = 0;
   out_3717264788004737814[268] = 0;
   out_3717264788004737814[269] = 0;
   out_3717264788004737814[270] = 0;
   out_3717264788004737814[271] = 0;
   out_3717264788004737814[272] = 0;
   out_3717264788004737814[273] = 0;
   out_3717264788004737814[274] = 0;
   out_3717264788004737814[275] = 0;
   out_3717264788004737814[276] = 0;
   out_3717264788004737814[277] = 0;
   out_3717264788004737814[278] = 0;
   out_3717264788004737814[279] = 0;
   out_3717264788004737814[280] = 0;
   out_3717264788004737814[281] = 0;
   out_3717264788004737814[282] = 0;
   out_3717264788004737814[283] = 0;
   out_3717264788004737814[284] = 0;
   out_3717264788004737814[285] = 1;
   out_3717264788004737814[286] = 0;
   out_3717264788004737814[287] = 0;
   out_3717264788004737814[288] = 0;
   out_3717264788004737814[289] = 0;
   out_3717264788004737814[290] = 0;
   out_3717264788004737814[291] = 0;
   out_3717264788004737814[292] = 0;
   out_3717264788004737814[293] = 0;
   out_3717264788004737814[294] = 0;
   out_3717264788004737814[295] = 0;
   out_3717264788004737814[296] = 0;
   out_3717264788004737814[297] = 0;
   out_3717264788004737814[298] = 0;
   out_3717264788004737814[299] = 0;
   out_3717264788004737814[300] = 0;
   out_3717264788004737814[301] = 0;
   out_3717264788004737814[302] = 0;
   out_3717264788004737814[303] = 0;
   out_3717264788004737814[304] = 1;
   out_3717264788004737814[305] = 0;
   out_3717264788004737814[306] = 0;
   out_3717264788004737814[307] = 0;
   out_3717264788004737814[308] = 0;
   out_3717264788004737814[309] = 0;
   out_3717264788004737814[310] = 0;
   out_3717264788004737814[311] = 0;
   out_3717264788004737814[312] = 0;
   out_3717264788004737814[313] = 0;
   out_3717264788004737814[314] = 0;
   out_3717264788004737814[315] = 0;
   out_3717264788004737814[316] = 0;
   out_3717264788004737814[317] = 0;
   out_3717264788004737814[318] = 0;
   out_3717264788004737814[319] = 0;
   out_3717264788004737814[320] = 0;
   out_3717264788004737814[321] = 0;
   out_3717264788004737814[322] = 0;
   out_3717264788004737814[323] = 1;
}
void h_4(double *state, double *unused, double *out_4985735844559886693) {
   out_4985735844559886693[0] = state[6] + state[9];
   out_4985735844559886693[1] = state[7] + state[10];
   out_4985735844559886693[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_8185087465061258054) {
   out_8185087465061258054[0] = 0;
   out_8185087465061258054[1] = 0;
   out_8185087465061258054[2] = 0;
   out_8185087465061258054[3] = 0;
   out_8185087465061258054[4] = 0;
   out_8185087465061258054[5] = 0;
   out_8185087465061258054[6] = 1;
   out_8185087465061258054[7] = 0;
   out_8185087465061258054[8] = 0;
   out_8185087465061258054[9] = 1;
   out_8185087465061258054[10] = 0;
   out_8185087465061258054[11] = 0;
   out_8185087465061258054[12] = 0;
   out_8185087465061258054[13] = 0;
   out_8185087465061258054[14] = 0;
   out_8185087465061258054[15] = 0;
   out_8185087465061258054[16] = 0;
   out_8185087465061258054[17] = 0;
   out_8185087465061258054[18] = 0;
   out_8185087465061258054[19] = 0;
   out_8185087465061258054[20] = 0;
   out_8185087465061258054[21] = 0;
   out_8185087465061258054[22] = 0;
   out_8185087465061258054[23] = 0;
   out_8185087465061258054[24] = 0;
   out_8185087465061258054[25] = 1;
   out_8185087465061258054[26] = 0;
   out_8185087465061258054[27] = 0;
   out_8185087465061258054[28] = 1;
   out_8185087465061258054[29] = 0;
   out_8185087465061258054[30] = 0;
   out_8185087465061258054[31] = 0;
   out_8185087465061258054[32] = 0;
   out_8185087465061258054[33] = 0;
   out_8185087465061258054[34] = 0;
   out_8185087465061258054[35] = 0;
   out_8185087465061258054[36] = 0;
   out_8185087465061258054[37] = 0;
   out_8185087465061258054[38] = 0;
   out_8185087465061258054[39] = 0;
   out_8185087465061258054[40] = 0;
   out_8185087465061258054[41] = 0;
   out_8185087465061258054[42] = 0;
   out_8185087465061258054[43] = 0;
   out_8185087465061258054[44] = 1;
   out_8185087465061258054[45] = 0;
   out_8185087465061258054[46] = 0;
   out_8185087465061258054[47] = 1;
   out_8185087465061258054[48] = 0;
   out_8185087465061258054[49] = 0;
   out_8185087465061258054[50] = 0;
   out_8185087465061258054[51] = 0;
   out_8185087465061258054[52] = 0;
   out_8185087465061258054[53] = 0;
}
void h_10(double *state, double *unused, double *out_7523717833555106396) {
   out_7523717833555106396[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_7523717833555106396[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_7523717833555106396[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_8066585459968072282) {
   out_8066585459968072282[0] = 0;
   out_8066585459968072282[1] = 9.8100000000000005*cos(state[1]);
   out_8066585459968072282[2] = 0;
   out_8066585459968072282[3] = 0;
   out_8066585459968072282[4] = -state[8];
   out_8066585459968072282[5] = state[7];
   out_8066585459968072282[6] = 0;
   out_8066585459968072282[7] = state[5];
   out_8066585459968072282[8] = -state[4];
   out_8066585459968072282[9] = 0;
   out_8066585459968072282[10] = 0;
   out_8066585459968072282[11] = 0;
   out_8066585459968072282[12] = 1;
   out_8066585459968072282[13] = 0;
   out_8066585459968072282[14] = 0;
   out_8066585459968072282[15] = 1;
   out_8066585459968072282[16] = 0;
   out_8066585459968072282[17] = 0;
   out_8066585459968072282[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_8066585459968072282[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_8066585459968072282[20] = 0;
   out_8066585459968072282[21] = state[8];
   out_8066585459968072282[22] = 0;
   out_8066585459968072282[23] = -state[6];
   out_8066585459968072282[24] = -state[5];
   out_8066585459968072282[25] = 0;
   out_8066585459968072282[26] = state[3];
   out_8066585459968072282[27] = 0;
   out_8066585459968072282[28] = 0;
   out_8066585459968072282[29] = 0;
   out_8066585459968072282[30] = 0;
   out_8066585459968072282[31] = 1;
   out_8066585459968072282[32] = 0;
   out_8066585459968072282[33] = 0;
   out_8066585459968072282[34] = 1;
   out_8066585459968072282[35] = 0;
   out_8066585459968072282[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_8066585459968072282[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_8066585459968072282[38] = 0;
   out_8066585459968072282[39] = -state[7];
   out_8066585459968072282[40] = state[6];
   out_8066585459968072282[41] = 0;
   out_8066585459968072282[42] = state[4];
   out_8066585459968072282[43] = -state[3];
   out_8066585459968072282[44] = 0;
   out_8066585459968072282[45] = 0;
   out_8066585459968072282[46] = 0;
   out_8066585459968072282[47] = 0;
   out_8066585459968072282[48] = 0;
   out_8066585459968072282[49] = 0;
   out_8066585459968072282[50] = 1;
   out_8066585459968072282[51] = 0;
   out_8066585459968072282[52] = 0;
   out_8066585459968072282[53] = 1;
}
void h_13(double *state, double *unused, double *out_8691195071729225502) {
   out_8691195071729225502[0] = state[3];
   out_8691195071729225502[1] = state[4];
   out_8691195071729225502[2] = state[5];
}
void H_13(double *state, double *unused, double *out_7049382783315960761) {
   out_7049382783315960761[0] = 0;
   out_7049382783315960761[1] = 0;
   out_7049382783315960761[2] = 0;
   out_7049382783315960761[3] = 1;
   out_7049382783315960761[4] = 0;
   out_7049382783315960761[5] = 0;
   out_7049382783315960761[6] = 0;
   out_7049382783315960761[7] = 0;
   out_7049382783315960761[8] = 0;
   out_7049382783315960761[9] = 0;
   out_7049382783315960761[10] = 0;
   out_7049382783315960761[11] = 0;
   out_7049382783315960761[12] = 0;
   out_7049382783315960761[13] = 0;
   out_7049382783315960761[14] = 0;
   out_7049382783315960761[15] = 0;
   out_7049382783315960761[16] = 0;
   out_7049382783315960761[17] = 0;
   out_7049382783315960761[18] = 0;
   out_7049382783315960761[19] = 0;
   out_7049382783315960761[20] = 0;
   out_7049382783315960761[21] = 0;
   out_7049382783315960761[22] = 1;
   out_7049382783315960761[23] = 0;
   out_7049382783315960761[24] = 0;
   out_7049382783315960761[25] = 0;
   out_7049382783315960761[26] = 0;
   out_7049382783315960761[27] = 0;
   out_7049382783315960761[28] = 0;
   out_7049382783315960761[29] = 0;
   out_7049382783315960761[30] = 0;
   out_7049382783315960761[31] = 0;
   out_7049382783315960761[32] = 0;
   out_7049382783315960761[33] = 0;
   out_7049382783315960761[34] = 0;
   out_7049382783315960761[35] = 0;
   out_7049382783315960761[36] = 0;
   out_7049382783315960761[37] = 0;
   out_7049382783315960761[38] = 0;
   out_7049382783315960761[39] = 0;
   out_7049382783315960761[40] = 0;
   out_7049382783315960761[41] = 1;
   out_7049382783315960761[42] = 0;
   out_7049382783315960761[43] = 0;
   out_7049382783315960761[44] = 0;
   out_7049382783315960761[45] = 0;
   out_7049382783315960761[46] = 0;
   out_7049382783315960761[47] = 0;
   out_7049382783315960761[48] = 0;
   out_7049382783315960761[49] = 0;
   out_7049382783315960761[50] = 0;
   out_7049382783315960761[51] = 0;
   out_7049382783315960761[52] = 0;
   out_7049382783315960761[53] = 0;
}
void h_14(double *state, double *unused, double *out_5802405105710856921) {
   out_5802405105710856921[0] = state[6];
   out_5802405105710856921[1] = state[7];
   out_5802405105710856921[2] = state[8];
}
void H_14(double *state, double *unused, double *out_6298415752308809033) {
   out_6298415752308809033[0] = 0;
   out_6298415752308809033[1] = 0;
   out_6298415752308809033[2] = 0;
   out_6298415752308809033[3] = 0;
   out_6298415752308809033[4] = 0;
   out_6298415752308809033[5] = 0;
   out_6298415752308809033[6] = 1;
   out_6298415752308809033[7] = 0;
   out_6298415752308809033[8] = 0;
   out_6298415752308809033[9] = 0;
   out_6298415752308809033[10] = 0;
   out_6298415752308809033[11] = 0;
   out_6298415752308809033[12] = 0;
   out_6298415752308809033[13] = 0;
   out_6298415752308809033[14] = 0;
   out_6298415752308809033[15] = 0;
   out_6298415752308809033[16] = 0;
   out_6298415752308809033[17] = 0;
   out_6298415752308809033[18] = 0;
   out_6298415752308809033[19] = 0;
   out_6298415752308809033[20] = 0;
   out_6298415752308809033[21] = 0;
   out_6298415752308809033[22] = 0;
   out_6298415752308809033[23] = 0;
   out_6298415752308809033[24] = 0;
   out_6298415752308809033[25] = 1;
   out_6298415752308809033[26] = 0;
   out_6298415752308809033[27] = 0;
   out_6298415752308809033[28] = 0;
   out_6298415752308809033[29] = 0;
   out_6298415752308809033[30] = 0;
   out_6298415752308809033[31] = 0;
   out_6298415752308809033[32] = 0;
   out_6298415752308809033[33] = 0;
   out_6298415752308809033[34] = 0;
   out_6298415752308809033[35] = 0;
   out_6298415752308809033[36] = 0;
   out_6298415752308809033[37] = 0;
   out_6298415752308809033[38] = 0;
   out_6298415752308809033[39] = 0;
   out_6298415752308809033[40] = 0;
   out_6298415752308809033[41] = 0;
   out_6298415752308809033[42] = 0;
   out_6298415752308809033[43] = 0;
   out_6298415752308809033[44] = 1;
   out_6298415752308809033[45] = 0;
   out_6298415752308809033[46] = 0;
   out_6298415752308809033[47] = 0;
   out_6298415752308809033[48] = 0;
   out_6298415752308809033[49] = 0;
   out_6298415752308809033[50] = 0;
   out_6298415752308809033[51] = 0;
   out_6298415752308809033[52] = 0;
   out_6298415752308809033[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_4824481475817153653) {
  err_fun(nom_x, delta_x, out_4824481475817153653);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_1286600035405986673) {
  inv_err_fun(nom_x, true_x, out_1286600035405986673);
}
void pose_H_mod_fun(double *state, double *out_6987434529857344309) {
  H_mod_fun(state, out_6987434529857344309);
}
void pose_f_fun(double *state, double dt, double *out_4259310665075184561) {
  f_fun(state,  dt, out_4259310665075184561);
}
void pose_F_fun(double *state, double dt, double *out_3717264788004737814) {
  F_fun(state,  dt, out_3717264788004737814);
}
void pose_h_4(double *state, double *unused, double *out_4985735844559886693) {
  h_4(state, unused, out_4985735844559886693);
}
void pose_H_4(double *state, double *unused, double *out_8185087465061258054) {
  H_4(state, unused, out_8185087465061258054);
}
void pose_h_10(double *state, double *unused, double *out_7523717833555106396) {
  h_10(state, unused, out_7523717833555106396);
}
void pose_H_10(double *state, double *unused, double *out_8066585459968072282) {
  H_10(state, unused, out_8066585459968072282);
}
void pose_h_13(double *state, double *unused, double *out_8691195071729225502) {
  h_13(state, unused, out_8691195071729225502);
}
void pose_H_13(double *state, double *unused, double *out_7049382783315960761) {
  H_13(state, unused, out_7049382783315960761);
}
void pose_h_14(double *state, double *unused, double *out_5802405105710856921) {
  h_14(state, unused, out_5802405105710856921);
}
void pose_H_14(double *state, double *unused, double *out_6298415752308809033) {
  H_14(state, unused, out_6298415752308809033);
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
