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
void err_fun(double *nom_x, double *delta_x, double *out_7447866501727851137) {
   out_7447866501727851137[0] = delta_x[0] + nom_x[0];
   out_7447866501727851137[1] = delta_x[1] + nom_x[1];
   out_7447866501727851137[2] = delta_x[2] + nom_x[2];
   out_7447866501727851137[3] = delta_x[3] + nom_x[3];
   out_7447866501727851137[4] = delta_x[4] + nom_x[4];
   out_7447866501727851137[5] = delta_x[5] + nom_x[5];
   out_7447866501727851137[6] = delta_x[6] + nom_x[6];
   out_7447866501727851137[7] = delta_x[7] + nom_x[7];
   out_7447866501727851137[8] = delta_x[8] + nom_x[8];
   out_7447866501727851137[9] = delta_x[9] + nom_x[9];
   out_7447866501727851137[10] = delta_x[10] + nom_x[10];
   out_7447866501727851137[11] = delta_x[11] + nom_x[11];
   out_7447866501727851137[12] = delta_x[12] + nom_x[12];
   out_7447866501727851137[13] = delta_x[13] + nom_x[13];
   out_7447866501727851137[14] = delta_x[14] + nom_x[14];
   out_7447866501727851137[15] = delta_x[15] + nom_x[15];
   out_7447866501727851137[16] = delta_x[16] + nom_x[16];
   out_7447866501727851137[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_7785789678703544914) {
   out_7785789678703544914[0] = -nom_x[0] + true_x[0];
   out_7785789678703544914[1] = -nom_x[1] + true_x[1];
   out_7785789678703544914[2] = -nom_x[2] + true_x[2];
   out_7785789678703544914[3] = -nom_x[3] + true_x[3];
   out_7785789678703544914[4] = -nom_x[4] + true_x[4];
   out_7785789678703544914[5] = -nom_x[5] + true_x[5];
   out_7785789678703544914[6] = -nom_x[6] + true_x[6];
   out_7785789678703544914[7] = -nom_x[7] + true_x[7];
   out_7785789678703544914[8] = -nom_x[8] + true_x[8];
   out_7785789678703544914[9] = -nom_x[9] + true_x[9];
   out_7785789678703544914[10] = -nom_x[10] + true_x[10];
   out_7785789678703544914[11] = -nom_x[11] + true_x[11];
   out_7785789678703544914[12] = -nom_x[12] + true_x[12];
   out_7785789678703544914[13] = -nom_x[13] + true_x[13];
   out_7785789678703544914[14] = -nom_x[14] + true_x[14];
   out_7785789678703544914[15] = -nom_x[15] + true_x[15];
   out_7785789678703544914[16] = -nom_x[16] + true_x[16];
   out_7785789678703544914[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_6563854452821526323) {
   out_6563854452821526323[0] = 1.0;
   out_6563854452821526323[1] = 0.0;
   out_6563854452821526323[2] = 0.0;
   out_6563854452821526323[3] = 0.0;
   out_6563854452821526323[4] = 0.0;
   out_6563854452821526323[5] = 0.0;
   out_6563854452821526323[6] = 0.0;
   out_6563854452821526323[7] = 0.0;
   out_6563854452821526323[8] = 0.0;
   out_6563854452821526323[9] = 0.0;
   out_6563854452821526323[10] = 0.0;
   out_6563854452821526323[11] = 0.0;
   out_6563854452821526323[12] = 0.0;
   out_6563854452821526323[13] = 0.0;
   out_6563854452821526323[14] = 0.0;
   out_6563854452821526323[15] = 0.0;
   out_6563854452821526323[16] = 0.0;
   out_6563854452821526323[17] = 0.0;
   out_6563854452821526323[18] = 0.0;
   out_6563854452821526323[19] = 1.0;
   out_6563854452821526323[20] = 0.0;
   out_6563854452821526323[21] = 0.0;
   out_6563854452821526323[22] = 0.0;
   out_6563854452821526323[23] = 0.0;
   out_6563854452821526323[24] = 0.0;
   out_6563854452821526323[25] = 0.0;
   out_6563854452821526323[26] = 0.0;
   out_6563854452821526323[27] = 0.0;
   out_6563854452821526323[28] = 0.0;
   out_6563854452821526323[29] = 0.0;
   out_6563854452821526323[30] = 0.0;
   out_6563854452821526323[31] = 0.0;
   out_6563854452821526323[32] = 0.0;
   out_6563854452821526323[33] = 0.0;
   out_6563854452821526323[34] = 0.0;
   out_6563854452821526323[35] = 0.0;
   out_6563854452821526323[36] = 0.0;
   out_6563854452821526323[37] = 0.0;
   out_6563854452821526323[38] = 1.0;
   out_6563854452821526323[39] = 0.0;
   out_6563854452821526323[40] = 0.0;
   out_6563854452821526323[41] = 0.0;
   out_6563854452821526323[42] = 0.0;
   out_6563854452821526323[43] = 0.0;
   out_6563854452821526323[44] = 0.0;
   out_6563854452821526323[45] = 0.0;
   out_6563854452821526323[46] = 0.0;
   out_6563854452821526323[47] = 0.0;
   out_6563854452821526323[48] = 0.0;
   out_6563854452821526323[49] = 0.0;
   out_6563854452821526323[50] = 0.0;
   out_6563854452821526323[51] = 0.0;
   out_6563854452821526323[52] = 0.0;
   out_6563854452821526323[53] = 0.0;
   out_6563854452821526323[54] = 0.0;
   out_6563854452821526323[55] = 0.0;
   out_6563854452821526323[56] = 0.0;
   out_6563854452821526323[57] = 1.0;
   out_6563854452821526323[58] = 0.0;
   out_6563854452821526323[59] = 0.0;
   out_6563854452821526323[60] = 0.0;
   out_6563854452821526323[61] = 0.0;
   out_6563854452821526323[62] = 0.0;
   out_6563854452821526323[63] = 0.0;
   out_6563854452821526323[64] = 0.0;
   out_6563854452821526323[65] = 0.0;
   out_6563854452821526323[66] = 0.0;
   out_6563854452821526323[67] = 0.0;
   out_6563854452821526323[68] = 0.0;
   out_6563854452821526323[69] = 0.0;
   out_6563854452821526323[70] = 0.0;
   out_6563854452821526323[71] = 0.0;
   out_6563854452821526323[72] = 0.0;
   out_6563854452821526323[73] = 0.0;
   out_6563854452821526323[74] = 0.0;
   out_6563854452821526323[75] = 0.0;
   out_6563854452821526323[76] = 1.0;
   out_6563854452821526323[77] = 0.0;
   out_6563854452821526323[78] = 0.0;
   out_6563854452821526323[79] = 0.0;
   out_6563854452821526323[80] = 0.0;
   out_6563854452821526323[81] = 0.0;
   out_6563854452821526323[82] = 0.0;
   out_6563854452821526323[83] = 0.0;
   out_6563854452821526323[84] = 0.0;
   out_6563854452821526323[85] = 0.0;
   out_6563854452821526323[86] = 0.0;
   out_6563854452821526323[87] = 0.0;
   out_6563854452821526323[88] = 0.0;
   out_6563854452821526323[89] = 0.0;
   out_6563854452821526323[90] = 0.0;
   out_6563854452821526323[91] = 0.0;
   out_6563854452821526323[92] = 0.0;
   out_6563854452821526323[93] = 0.0;
   out_6563854452821526323[94] = 0.0;
   out_6563854452821526323[95] = 1.0;
   out_6563854452821526323[96] = 0.0;
   out_6563854452821526323[97] = 0.0;
   out_6563854452821526323[98] = 0.0;
   out_6563854452821526323[99] = 0.0;
   out_6563854452821526323[100] = 0.0;
   out_6563854452821526323[101] = 0.0;
   out_6563854452821526323[102] = 0.0;
   out_6563854452821526323[103] = 0.0;
   out_6563854452821526323[104] = 0.0;
   out_6563854452821526323[105] = 0.0;
   out_6563854452821526323[106] = 0.0;
   out_6563854452821526323[107] = 0.0;
   out_6563854452821526323[108] = 0.0;
   out_6563854452821526323[109] = 0.0;
   out_6563854452821526323[110] = 0.0;
   out_6563854452821526323[111] = 0.0;
   out_6563854452821526323[112] = 0.0;
   out_6563854452821526323[113] = 0.0;
   out_6563854452821526323[114] = 1.0;
   out_6563854452821526323[115] = 0.0;
   out_6563854452821526323[116] = 0.0;
   out_6563854452821526323[117] = 0.0;
   out_6563854452821526323[118] = 0.0;
   out_6563854452821526323[119] = 0.0;
   out_6563854452821526323[120] = 0.0;
   out_6563854452821526323[121] = 0.0;
   out_6563854452821526323[122] = 0.0;
   out_6563854452821526323[123] = 0.0;
   out_6563854452821526323[124] = 0.0;
   out_6563854452821526323[125] = 0.0;
   out_6563854452821526323[126] = 0.0;
   out_6563854452821526323[127] = 0.0;
   out_6563854452821526323[128] = 0.0;
   out_6563854452821526323[129] = 0.0;
   out_6563854452821526323[130] = 0.0;
   out_6563854452821526323[131] = 0.0;
   out_6563854452821526323[132] = 0.0;
   out_6563854452821526323[133] = 1.0;
   out_6563854452821526323[134] = 0.0;
   out_6563854452821526323[135] = 0.0;
   out_6563854452821526323[136] = 0.0;
   out_6563854452821526323[137] = 0.0;
   out_6563854452821526323[138] = 0.0;
   out_6563854452821526323[139] = 0.0;
   out_6563854452821526323[140] = 0.0;
   out_6563854452821526323[141] = 0.0;
   out_6563854452821526323[142] = 0.0;
   out_6563854452821526323[143] = 0.0;
   out_6563854452821526323[144] = 0.0;
   out_6563854452821526323[145] = 0.0;
   out_6563854452821526323[146] = 0.0;
   out_6563854452821526323[147] = 0.0;
   out_6563854452821526323[148] = 0.0;
   out_6563854452821526323[149] = 0.0;
   out_6563854452821526323[150] = 0.0;
   out_6563854452821526323[151] = 0.0;
   out_6563854452821526323[152] = 1.0;
   out_6563854452821526323[153] = 0.0;
   out_6563854452821526323[154] = 0.0;
   out_6563854452821526323[155] = 0.0;
   out_6563854452821526323[156] = 0.0;
   out_6563854452821526323[157] = 0.0;
   out_6563854452821526323[158] = 0.0;
   out_6563854452821526323[159] = 0.0;
   out_6563854452821526323[160] = 0.0;
   out_6563854452821526323[161] = 0.0;
   out_6563854452821526323[162] = 0.0;
   out_6563854452821526323[163] = 0.0;
   out_6563854452821526323[164] = 0.0;
   out_6563854452821526323[165] = 0.0;
   out_6563854452821526323[166] = 0.0;
   out_6563854452821526323[167] = 0.0;
   out_6563854452821526323[168] = 0.0;
   out_6563854452821526323[169] = 0.0;
   out_6563854452821526323[170] = 0.0;
   out_6563854452821526323[171] = 1.0;
   out_6563854452821526323[172] = 0.0;
   out_6563854452821526323[173] = 0.0;
   out_6563854452821526323[174] = 0.0;
   out_6563854452821526323[175] = 0.0;
   out_6563854452821526323[176] = 0.0;
   out_6563854452821526323[177] = 0.0;
   out_6563854452821526323[178] = 0.0;
   out_6563854452821526323[179] = 0.0;
   out_6563854452821526323[180] = 0.0;
   out_6563854452821526323[181] = 0.0;
   out_6563854452821526323[182] = 0.0;
   out_6563854452821526323[183] = 0.0;
   out_6563854452821526323[184] = 0.0;
   out_6563854452821526323[185] = 0.0;
   out_6563854452821526323[186] = 0.0;
   out_6563854452821526323[187] = 0.0;
   out_6563854452821526323[188] = 0.0;
   out_6563854452821526323[189] = 0.0;
   out_6563854452821526323[190] = 1.0;
   out_6563854452821526323[191] = 0.0;
   out_6563854452821526323[192] = 0.0;
   out_6563854452821526323[193] = 0.0;
   out_6563854452821526323[194] = 0.0;
   out_6563854452821526323[195] = 0.0;
   out_6563854452821526323[196] = 0.0;
   out_6563854452821526323[197] = 0.0;
   out_6563854452821526323[198] = 0.0;
   out_6563854452821526323[199] = 0.0;
   out_6563854452821526323[200] = 0.0;
   out_6563854452821526323[201] = 0.0;
   out_6563854452821526323[202] = 0.0;
   out_6563854452821526323[203] = 0.0;
   out_6563854452821526323[204] = 0.0;
   out_6563854452821526323[205] = 0.0;
   out_6563854452821526323[206] = 0.0;
   out_6563854452821526323[207] = 0.0;
   out_6563854452821526323[208] = 0.0;
   out_6563854452821526323[209] = 1.0;
   out_6563854452821526323[210] = 0.0;
   out_6563854452821526323[211] = 0.0;
   out_6563854452821526323[212] = 0.0;
   out_6563854452821526323[213] = 0.0;
   out_6563854452821526323[214] = 0.0;
   out_6563854452821526323[215] = 0.0;
   out_6563854452821526323[216] = 0.0;
   out_6563854452821526323[217] = 0.0;
   out_6563854452821526323[218] = 0.0;
   out_6563854452821526323[219] = 0.0;
   out_6563854452821526323[220] = 0.0;
   out_6563854452821526323[221] = 0.0;
   out_6563854452821526323[222] = 0.0;
   out_6563854452821526323[223] = 0.0;
   out_6563854452821526323[224] = 0.0;
   out_6563854452821526323[225] = 0.0;
   out_6563854452821526323[226] = 0.0;
   out_6563854452821526323[227] = 0.0;
   out_6563854452821526323[228] = 1.0;
   out_6563854452821526323[229] = 0.0;
   out_6563854452821526323[230] = 0.0;
   out_6563854452821526323[231] = 0.0;
   out_6563854452821526323[232] = 0.0;
   out_6563854452821526323[233] = 0.0;
   out_6563854452821526323[234] = 0.0;
   out_6563854452821526323[235] = 0.0;
   out_6563854452821526323[236] = 0.0;
   out_6563854452821526323[237] = 0.0;
   out_6563854452821526323[238] = 0.0;
   out_6563854452821526323[239] = 0.0;
   out_6563854452821526323[240] = 0.0;
   out_6563854452821526323[241] = 0.0;
   out_6563854452821526323[242] = 0.0;
   out_6563854452821526323[243] = 0.0;
   out_6563854452821526323[244] = 0.0;
   out_6563854452821526323[245] = 0.0;
   out_6563854452821526323[246] = 0.0;
   out_6563854452821526323[247] = 1.0;
   out_6563854452821526323[248] = 0.0;
   out_6563854452821526323[249] = 0.0;
   out_6563854452821526323[250] = 0.0;
   out_6563854452821526323[251] = 0.0;
   out_6563854452821526323[252] = 0.0;
   out_6563854452821526323[253] = 0.0;
   out_6563854452821526323[254] = 0.0;
   out_6563854452821526323[255] = 0.0;
   out_6563854452821526323[256] = 0.0;
   out_6563854452821526323[257] = 0.0;
   out_6563854452821526323[258] = 0.0;
   out_6563854452821526323[259] = 0.0;
   out_6563854452821526323[260] = 0.0;
   out_6563854452821526323[261] = 0.0;
   out_6563854452821526323[262] = 0.0;
   out_6563854452821526323[263] = 0.0;
   out_6563854452821526323[264] = 0.0;
   out_6563854452821526323[265] = 0.0;
   out_6563854452821526323[266] = 1.0;
   out_6563854452821526323[267] = 0.0;
   out_6563854452821526323[268] = 0.0;
   out_6563854452821526323[269] = 0.0;
   out_6563854452821526323[270] = 0.0;
   out_6563854452821526323[271] = 0.0;
   out_6563854452821526323[272] = 0.0;
   out_6563854452821526323[273] = 0.0;
   out_6563854452821526323[274] = 0.0;
   out_6563854452821526323[275] = 0.0;
   out_6563854452821526323[276] = 0.0;
   out_6563854452821526323[277] = 0.0;
   out_6563854452821526323[278] = 0.0;
   out_6563854452821526323[279] = 0.0;
   out_6563854452821526323[280] = 0.0;
   out_6563854452821526323[281] = 0.0;
   out_6563854452821526323[282] = 0.0;
   out_6563854452821526323[283] = 0.0;
   out_6563854452821526323[284] = 0.0;
   out_6563854452821526323[285] = 1.0;
   out_6563854452821526323[286] = 0.0;
   out_6563854452821526323[287] = 0.0;
   out_6563854452821526323[288] = 0.0;
   out_6563854452821526323[289] = 0.0;
   out_6563854452821526323[290] = 0.0;
   out_6563854452821526323[291] = 0.0;
   out_6563854452821526323[292] = 0.0;
   out_6563854452821526323[293] = 0.0;
   out_6563854452821526323[294] = 0.0;
   out_6563854452821526323[295] = 0.0;
   out_6563854452821526323[296] = 0.0;
   out_6563854452821526323[297] = 0.0;
   out_6563854452821526323[298] = 0.0;
   out_6563854452821526323[299] = 0.0;
   out_6563854452821526323[300] = 0.0;
   out_6563854452821526323[301] = 0.0;
   out_6563854452821526323[302] = 0.0;
   out_6563854452821526323[303] = 0.0;
   out_6563854452821526323[304] = 1.0;
   out_6563854452821526323[305] = 0.0;
   out_6563854452821526323[306] = 0.0;
   out_6563854452821526323[307] = 0.0;
   out_6563854452821526323[308] = 0.0;
   out_6563854452821526323[309] = 0.0;
   out_6563854452821526323[310] = 0.0;
   out_6563854452821526323[311] = 0.0;
   out_6563854452821526323[312] = 0.0;
   out_6563854452821526323[313] = 0.0;
   out_6563854452821526323[314] = 0.0;
   out_6563854452821526323[315] = 0.0;
   out_6563854452821526323[316] = 0.0;
   out_6563854452821526323[317] = 0.0;
   out_6563854452821526323[318] = 0.0;
   out_6563854452821526323[319] = 0.0;
   out_6563854452821526323[320] = 0.0;
   out_6563854452821526323[321] = 0.0;
   out_6563854452821526323[322] = 0.0;
   out_6563854452821526323[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_2793828474143512039) {
   out_2793828474143512039[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_2793828474143512039[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_2793828474143512039[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_2793828474143512039[3] = dt*state[12] + state[3];
   out_2793828474143512039[4] = dt*state[13] + state[4];
   out_2793828474143512039[5] = dt*state[14] + state[5];
   out_2793828474143512039[6] = state[6];
   out_2793828474143512039[7] = state[7];
   out_2793828474143512039[8] = state[8];
   out_2793828474143512039[9] = state[9];
   out_2793828474143512039[10] = state[10];
   out_2793828474143512039[11] = state[11];
   out_2793828474143512039[12] = state[12];
   out_2793828474143512039[13] = state[13];
   out_2793828474143512039[14] = state[14];
   out_2793828474143512039[15] = state[15];
   out_2793828474143512039[16] = state[16];
   out_2793828474143512039[17] = state[17];
}
void F_fun(double *state, double dt, double *out_8412636674745133020) {
   out_8412636674745133020[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8412636674745133020[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8412636674745133020[2] = 0;
   out_8412636674745133020[3] = 0;
   out_8412636674745133020[4] = 0;
   out_8412636674745133020[5] = 0;
   out_8412636674745133020[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8412636674745133020[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8412636674745133020[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8412636674745133020[9] = 0;
   out_8412636674745133020[10] = 0;
   out_8412636674745133020[11] = 0;
   out_8412636674745133020[12] = 0;
   out_8412636674745133020[13] = 0;
   out_8412636674745133020[14] = 0;
   out_8412636674745133020[15] = 0;
   out_8412636674745133020[16] = 0;
   out_8412636674745133020[17] = 0;
   out_8412636674745133020[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8412636674745133020[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8412636674745133020[20] = 0;
   out_8412636674745133020[21] = 0;
   out_8412636674745133020[22] = 0;
   out_8412636674745133020[23] = 0;
   out_8412636674745133020[24] = 0;
   out_8412636674745133020[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8412636674745133020[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8412636674745133020[27] = 0;
   out_8412636674745133020[28] = 0;
   out_8412636674745133020[29] = 0;
   out_8412636674745133020[30] = 0;
   out_8412636674745133020[31] = 0;
   out_8412636674745133020[32] = 0;
   out_8412636674745133020[33] = 0;
   out_8412636674745133020[34] = 0;
   out_8412636674745133020[35] = 0;
   out_8412636674745133020[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8412636674745133020[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8412636674745133020[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8412636674745133020[39] = 0;
   out_8412636674745133020[40] = 0;
   out_8412636674745133020[41] = 0;
   out_8412636674745133020[42] = 0;
   out_8412636674745133020[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8412636674745133020[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8412636674745133020[45] = 0;
   out_8412636674745133020[46] = 0;
   out_8412636674745133020[47] = 0;
   out_8412636674745133020[48] = 0;
   out_8412636674745133020[49] = 0;
   out_8412636674745133020[50] = 0;
   out_8412636674745133020[51] = 0;
   out_8412636674745133020[52] = 0;
   out_8412636674745133020[53] = 0;
   out_8412636674745133020[54] = 0;
   out_8412636674745133020[55] = 0;
   out_8412636674745133020[56] = 0;
   out_8412636674745133020[57] = 1;
   out_8412636674745133020[58] = 0;
   out_8412636674745133020[59] = 0;
   out_8412636674745133020[60] = 0;
   out_8412636674745133020[61] = 0;
   out_8412636674745133020[62] = 0;
   out_8412636674745133020[63] = 0;
   out_8412636674745133020[64] = 0;
   out_8412636674745133020[65] = 0;
   out_8412636674745133020[66] = dt;
   out_8412636674745133020[67] = 0;
   out_8412636674745133020[68] = 0;
   out_8412636674745133020[69] = 0;
   out_8412636674745133020[70] = 0;
   out_8412636674745133020[71] = 0;
   out_8412636674745133020[72] = 0;
   out_8412636674745133020[73] = 0;
   out_8412636674745133020[74] = 0;
   out_8412636674745133020[75] = 0;
   out_8412636674745133020[76] = 1;
   out_8412636674745133020[77] = 0;
   out_8412636674745133020[78] = 0;
   out_8412636674745133020[79] = 0;
   out_8412636674745133020[80] = 0;
   out_8412636674745133020[81] = 0;
   out_8412636674745133020[82] = 0;
   out_8412636674745133020[83] = 0;
   out_8412636674745133020[84] = 0;
   out_8412636674745133020[85] = dt;
   out_8412636674745133020[86] = 0;
   out_8412636674745133020[87] = 0;
   out_8412636674745133020[88] = 0;
   out_8412636674745133020[89] = 0;
   out_8412636674745133020[90] = 0;
   out_8412636674745133020[91] = 0;
   out_8412636674745133020[92] = 0;
   out_8412636674745133020[93] = 0;
   out_8412636674745133020[94] = 0;
   out_8412636674745133020[95] = 1;
   out_8412636674745133020[96] = 0;
   out_8412636674745133020[97] = 0;
   out_8412636674745133020[98] = 0;
   out_8412636674745133020[99] = 0;
   out_8412636674745133020[100] = 0;
   out_8412636674745133020[101] = 0;
   out_8412636674745133020[102] = 0;
   out_8412636674745133020[103] = 0;
   out_8412636674745133020[104] = dt;
   out_8412636674745133020[105] = 0;
   out_8412636674745133020[106] = 0;
   out_8412636674745133020[107] = 0;
   out_8412636674745133020[108] = 0;
   out_8412636674745133020[109] = 0;
   out_8412636674745133020[110] = 0;
   out_8412636674745133020[111] = 0;
   out_8412636674745133020[112] = 0;
   out_8412636674745133020[113] = 0;
   out_8412636674745133020[114] = 1;
   out_8412636674745133020[115] = 0;
   out_8412636674745133020[116] = 0;
   out_8412636674745133020[117] = 0;
   out_8412636674745133020[118] = 0;
   out_8412636674745133020[119] = 0;
   out_8412636674745133020[120] = 0;
   out_8412636674745133020[121] = 0;
   out_8412636674745133020[122] = 0;
   out_8412636674745133020[123] = 0;
   out_8412636674745133020[124] = 0;
   out_8412636674745133020[125] = 0;
   out_8412636674745133020[126] = 0;
   out_8412636674745133020[127] = 0;
   out_8412636674745133020[128] = 0;
   out_8412636674745133020[129] = 0;
   out_8412636674745133020[130] = 0;
   out_8412636674745133020[131] = 0;
   out_8412636674745133020[132] = 0;
   out_8412636674745133020[133] = 1;
   out_8412636674745133020[134] = 0;
   out_8412636674745133020[135] = 0;
   out_8412636674745133020[136] = 0;
   out_8412636674745133020[137] = 0;
   out_8412636674745133020[138] = 0;
   out_8412636674745133020[139] = 0;
   out_8412636674745133020[140] = 0;
   out_8412636674745133020[141] = 0;
   out_8412636674745133020[142] = 0;
   out_8412636674745133020[143] = 0;
   out_8412636674745133020[144] = 0;
   out_8412636674745133020[145] = 0;
   out_8412636674745133020[146] = 0;
   out_8412636674745133020[147] = 0;
   out_8412636674745133020[148] = 0;
   out_8412636674745133020[149] = 0;
   out_8412636674745133020[150] = 0;
   out_8412636674745133020[151] = 0;
   out_8412636674745133020[152] = 1;
   out_8412636674745133020[153] = 0;
   out_8412636674745133020[154] = 0;
   out_8412636674745133020[155] = 0;
   out_8412636674745133020[156] = 0;
   out_8412636674745133020[157] = 0;
   out_8412636674745133020[158] = 0;
   out_8412636674745133020[159] = 0;
   out_8412636674745133020[160] = 0;
   out_8412636674745133020[161] = 0;
   out_8412636674745133020[162] = 0;
   out_8412636674745133020[163] = 0;
   out_8412636674745133020[164] = 0;
   out_8412636674745133020[165] = 0;
   out_8412636674745133020[166] = 0;
   out_8412636674745133020[167] = 0;
   out_8412636674745133020[168] = 0;
   out_8412636674745133020[169] = 0;
   out_8412636674745133020[170] = 0;
   out_8412636674745133020[171] = 1;
   out_8412636674745133020[172] = 0;
   out_8412636674745133020[173] = 0;
   out_8412636674745133020[174] = 0;
   out_8412636674745133020[175] = 0;
   out_8412636674745133020[176] = 0;
   out_8412636674745133020[177] = 0;
   out_8412636674745133020[178] = 0;
   out_8412636674745133020[179] = 0;
   out_8412636674745133020[180] = 0;
   out_8412636674745133020[181] = 0;
   out_8412636674745133020[182] = 0;
   out_8412636674745133020[183] = 0;
   out_8412636674745133020[184] = 0;
   out_8412636674745133020[185] = 0;
   out_8412636674745133020[186] = 0;
   out_8412636674745133020[187] = 0;
   out_8412636674745133020[188] = 0;
   out_8412636674745133020[189] = 0;
   out_8412636674745133020[190] = 1;
   out_8412636674745133020[191] = 0;
   out_8412636674745133020[192] = 0;
   out_8412636674745133020[193] = 0;
   out_8412636674745133020[194] = 0;
   out_8412636674745133020[195] = 0;
   out_8412636674745133020[196] = 0;
   out_8412636674745133020[197] = 0;
   out_8412636674745133020[198] = 0;
   out_8412636674745133020[199] = 0;
   out_8412636674745133020[200] = 0;
   out_8412636674745133020[201] = 0;
   out_8412636674745133020[202] = 0;
   out_8412636674745133020[203] = 0;
   out_8412636674745133020[204] = 0;
   out_8412636674745133020[205] = 0;
   out_8412636674745133020[206] = 0;
   out_8412636674745133020[207] = 0;
   out_8412636674745133020[208] = 0;
   out_8412636674745133020[209] = 1;
   out_8412636674745133020[210] = 0;
   out_8412636674745133020[211] = 0;
   out_8412636674745133020[212] = 0;
   out_8412636674745133020[213] = 0;
   out_8412636674745133020[214] = 0;
   out_8412636674745133020[215] = 0;
   out_8412636674745133020[216] = 0;
   out_8412636674745133020[217] = 0;
   out_8412636674745133020[218] = 0;
   out_8412636674745133020[219] = 0;
   out_8412636674745133020[220] = 0;
   out_8412636674745133020[221] = 0;
   out_8412636674745133020[222] = 0;
   out_8412636674745133020[223] = 0;
   out_8412636674745133020[224] = 0;
   out_8412636674745133020[225] = 0;
   out_8412636674745133020[226] = 0;
   out_8412636674745133020[227] = 0;
   out_8412636674745133020[228] = 1;
   out_8412636674745133020[229] = 0;
   out_8412636674745133020[230] = 0;
   out_8412636674745133020[231] = 0;
   out_8412636674745133020[232] = 0;
   out_8412636674745133020[233] = 0;
   out_8412636674745133020[234] = 0;
   out_8412636674745133020[235] = 0;
   out_8412636674745133020[236] = 0;
   out_8412636674745133020[237] = 0;
   out_8412636674745133020[238] = 0;
   out_8412636674745133020[239] = 0;
   out_8412636674745133020[240] = 0;
   out_8412636674745133020[241] = 0;
   out_8412636674745133020[242] = 0;
   out_8412636674745133020[243] = 0;
   out_8412636674745133020[244] = 0;
   out_8412636674745133020[245] = 0;
   out_8412636674745133020[246] = 0;
   out_8412636674745133020[247] = 1;
   out_8412636674745133020[248] = 0;
   out_8412636674745133020[249] = 0;
   out_8412636674745133020[250] = 0;
   out_8412636674745133020[251] = 0;
   out_8412636674745133020[252] = 0;
   out_8412636674745133020[253] = 0;
   out_8412636674745133020[254] = 0;
   out_8412636674745133020[255] = 0;
   out_8412636674745133020[256] = 0;
   out_8412636674745133020[257] = 0;
   out_8412636674745133020[258] = 0;
   out_8412636674745133020[259] = 0;
   out_8412636674745133020[260] = 0;
   out_8412636674745133020[261] = 0;
   out_8412636674745133020[262] = 0;
   out_8412636674745133020[263] = 0;
   out_8412636674745133020[264] = 0;
   out_8412636674745133020[265] = 0;
   out_8412636674745133020[266] = 1;
   out_8412636674745133020[267] = 0;
   out_8412636674745133020[268] = 0;
   out_8412636674745133020[269] = 0;
   out_8412636674745133020[270] = 0;
   out_8412636674745133020[271] = 0;
   out_8412636674745133020[272] = 0;
   out_8412636674745133020[273] = 0;
   out_8412636674745133020[274] = 0;
   out_8412636674745133020[275] = 0;
   out_8412636674745133020[276] = 0;
   out_8412636674745133020[277] = 0;
   out_8412636674745133020[278] = 0;
   out_8412636674745133020[279] = 0;
   out_8412636674745133020[280] = 0;
   out_8412636674745133020[281] = 0;
   out_8412636674745133020[282] = 0;
   out_8412636674745133020[283] = 0;
   out_8412636674745133020[284] = 0;
   out_8412636674745133020[285] = 1;
   out_8412636674745133020[286] = 0;
   out_8412636674745133020[287] = 0;
   out_8412636674745133020[288] = 0;
   out_8412636674745133020[289] = 0;
   out_8412636674745133020[290] = 0;
   out_8412636674745133020[291] = 0;
   out_8412636674745133020[292] = 0;
   out_8412636674745133020[293] = 0;
   out_8412636674745133020[294] = 0;
   out_8412636674745133020[295] = 0;
   out_8412636674745133020[296] = 0;
   out_8412636674745133020[297] = 0;
   out_8412636674745133020[298] = 0;
   out_8412636674745133020[299] = 0;
   out_8412636674745133020[300] = 0;
   out_8412636674745133020[301] = 0;
   out_8412636674745133020[302] = 0;
   out_8412636674745133020[303] = 0;
   out_8412636674745133020[304] = 1;
   out_8412636674745133020[305] = 0;
   out_8412636674745133020[306] = 0;
   out_8412636674745133020[307] = 0;
   out_8412636674745133020[308] = 0;
   out_8412636674745133020[309] = 0;
   out_8412636674745133020[310] = 0;
   out_8412636674745133020[311] = 0;
   out_8412636674745133020[312] = 0;
   out_8412636674745133020[313] = 0;
   out_8412636674745133020[314] = 0;
   out_8412636674745133020[315] = 0;
   out_8412636674745133020[316] = 0;
   out_8412636674745133020[317] = 0;
   out_8412636674745133020[318] = 0;
   out_8412636674745133020[319] = 0;
   out_8412636674745133020[320] = 0;
   out_8412636674745133020[321] = 0;
   out_8412636674745133020[322] = 0;
   out_8412636674745133020[323] = 1;
}
void h_4(double *state, double *unused, double *out_7926877625634424788) {
   out_7926877625634424788[0] = state[6] + state[9];
   out_7926877625634424788[1] = state[7] + state[10];
   out_7926877625634424788[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_2380507213236295019) {
   out_2380507213236295019[0] = 0;
   out_2380507213236295019[1] = 0;
   out_2380507213236295019[2] = 0;
   out_2380507213236295019[3] = 0;
   out_2380507213236295019[4] = 0;
   out_2380507213236295019[5] = 0;
   out_2380507213236295019[6] = 1;
   out_2380507213236295019[7] = 0;
   out_2380507213236295019[8] = 0;
   out_2380507213236295019[9] = 1;
   out_2380507213236295019[10] = 0;
   out_2380507213236295019[11] = 0;
   out_2380507213236295019[12] = 0;
   out_2380507213236295019[13] = 0;
   out_2380507213236295019[14] = 0;
   out_2380507213236295019[15] = 0;
   out_2380507213236295019[16] = 0;
   out_2380507213236295019[17] = 0;
   out_2380507213236295019[18] = 0;
   out_2380507213236295019[19] = 0;
   out_2380507213236295019[20] = 0;
   out_2380507213236295019[21] = 0;
   out_2380507213236295019[22] = 0;
   out_2380507213236295019[23] = 0;
   out_2380507213236295019[24] = 0;
   out_2380507213236295019[25] = 1;
   out_2380507213236295019[26] = 0;
   out_2380507213236295019[27] = 0;
   out_2380507213236295019[28] = 1;
   out_2380507213236295019[29] = 0;
   out_2380507213236295019[30] = 0;
   out_2380507213236295019[31] = 0;
   out_2380507213236295019[32] = 0;
   out_2380507213236295019[33] = 0;
   out_2380507213236295019[34] = 0;
   out_2380507213236295019[35] = 0;
   out_2380507213236295019[36] = 0;
   out_2380507213236295019[37] = 0;
   out_2380507213236295019[38] = 0;
   out_2380507213236295019[39] = 0;
   out_2380507213236295019[40] = 0;
   out_2380507213236295019[41] = 0;
   out_2380507213236295019[42] = 0;
   out_2380507213236295019[43] = 0;
   out_2380507213236295019[44] = 1;
   out_2380507213236295019[45] = 0;
   out_2380507213236295019[46] = 0;
   out_2380507213236295019[47] = 1;
   out_2380507213236295019[48] = 0;
   out_2380507213236295019[49] = 0;
   out_2380507213236295019[50] = 0;
   out_2380507213236295019[51] = 0;
   out_2380507213236295019[52] = 0;
   out_2380507213236295019[53] = 0;
}
void h_10(double *state, double *unused, double *out_361688692053864160) {
   out_361688692053864160[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_361688692053864160[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_361688692053864160[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_1121535886534975882) {
   out_1121535886534975882[0] = 0;
   out_1121535886534975882[1] = 9.8100000000000005*cos(state[1]);
   out_1121535886534975882[2] = 0;
   out_1121535886534975882[3] = 0;
   out_1121535886534975882[4] = -state[8];
   out_1121535886534975882[5] = state[7];
   out_1121535886534975882[6] = 0;
   out_1121535886534975882[7] = state[5];
   out_1121535886534975882[8] = -state[4];
   out_1121535886534975882[9] = 0;
   out_1121535886534975882[10] = 0;
   out_1121535886534975882[11] = 0;
   out_1121535886534975882[12] = 1;
   out_1121535886534975882[13] = 0;
   out_1121535886534975882[14] = 0;
   out_1121535886534975882[15] = 1;
   out_1121535886534975882[16] = 0;
   out_1121535886534975882[17] = 0;
   out_1121535886534975882[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_1121535886534975882[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_1121535886534975882[20] = 0;
   out_1121535886534975882[21] = state[8];
   out_1121535886534975882[22] = 0;
   out_1121535886534975882[23] = -state[6];
   out_1121535886534975882[24] = -state[5];
   out_1121535886534975882[25] = 0;
   out_1121535886534975882[26] = state[3];
   out_1121535886534975882[27] = 0;
   out_1121535886534975882[28] = 0;
   out_1121535886534975882[29] = 0;
   out_1121535886534975882[30] = 0;
   out_1121535886534975882[31] = 1;
   out_1121535886534975882[32] = 0;
   out_1121535886534975882[33] = 0;
   out_1121535886534975882[34] = 1;
   out_1121535886534975882[35] = 0;
   out_1121535886534975882[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_1121535886534975882[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_1121535886534975882[38] = 0;
   out_1121535886534975882[39] = -state[7];
   out_1121535886534975882[40] = state[6];
   out_1121535886534975882[41] = 0;
   out_1121535886534975882[42] = state[4];
   out_1121535886534975882[43] = -state[3];
   out_1121535886534975882[44] = 0;
   out_1121535886534975882[45] = 0;
   out_1121535886534975882[46] = 0;
   out_1121535886534975882[47] = 0;
   out_1121535886534975882[48] = 0;
   out_1121535886534975882[49] = 0;
   out_1121535886534975882[50] = 1;
   out_1121535886534975882[51] = 0;
   out_1121535886534975882[52] = 0;
   out_1121535886534975882[53] = 1;
}
void h_13(double *state, double *unused, double *out_8606522882325995262) {
   out_8606522882325995262[0] = state[3];
   out_8606522882325995262[1] = state[4];
   out_8606522882325995262[2] = state[5];
}
void H_13(double *state, double *unused, double *out_831766612096037782) {
   out_831766612096037782[0] = 0;
   out_831766612096037782[1] = 0;
   out_831766612096037782[2] = 0;
   out_831766612096037782[3] = 1;
   out_831766612096037782[4] = 0;
   out_831766612096037782[5] = 0;
   out_831766612096037782[6] = 0;
   out_831766612096037782[7] = 0;
   out_831766612096037782[8] = 0;
   out_831766612096037782[9] = 0;
   out_831766612096037782[10] = 0;
   out_831766612096037782[11] = 0;
   out_831766612096037782[12] = 0;
   out_831766612096037782[13] = 0;
   out_831766612096037782[14] = 0;
   out_831766612096037782[15] = 0;
   out_831766612096037782[16] = 0;
   out_831766612096037782[17] = 0;
   out_831766612096037782[18] = 0;
   out_831766612096037782[19] = 0;
   out_831766612096037782[20] = 0;
   out_831766612096037782[21] = 0;
   out_831766612096037782[22] = 1;
   out_831766612096037782[23] = 0;
   out_831766612096037782[24] = 0;
   out_831766612096037782[25] = 0;
   out_831766612096037782[26] = 0;
   out_831766612096037782[27] = 0;
   out_831766612096037782[28] = 0;
   out_831766612096037782[29] = 0;
   out_831766612096037782[30] = 0;
   out_831766612096037782[31] = 0;
   out_831766612096037782[32] = 0;
   out_831766612096037782[33] = 0;
   out_831766612096037782[34] = 0;
   out_831766612096037782[35] = 0;
   out_831766612096037782[36] = 0;
   out_831766612096037782[37] = 0;
   out_831766612096037782[38] = 0;
   out_831766612096037782[39] = 0;
   out_831766612096037782[40] = 0;
   out_831766612096037782[41] = 1;
   out_831766612096037782[42] = 0;
   out_831766612096037782[43] = 0;
   out_831766612096037782[44] = 0;
   out_831766612096037782[45] = 0;
   out_831766612096037782[46] = 0;
   out_831766612096037782[47] = 0;
   out_831766612096037782[48] = 0;
   out_831766612096037782[49] = 0;
   out_831766612096037782[50] = 0;
   out_831766612096037782[51] = 0;
   out_831766612096037782[52] = 0;
   out_831766612096037782[53] = 0;
}
void h_14(double *state, double *unused, double *out_805342008965213067) {
   out_805342008965213067[0] = state[6];
   out_805342008965213067[1] = state[7];
   out_805342008965213067[2] = state[8];
}
void H_14(double *state, double *unused, double *out_2815623739881178618) {
   out_2815623739881178618[0] = 0;
   out_2815623739881178618[1] = 0;
   out_2815623739881178618[2] = 0;
   out_2815623739881178618[3] = 0;
   out_2815623739881178618[4] = 0;
   out_2815623739881178618[5] = 0;
   out_2815623739881178618[6] = 1;
   out_2815623739881178618[7] = 0;
   out_2815623739881178618[8] = 0;
   out_2815623739881178618[9] = 0;
   out_2815623739881178618[10] = 0;
   out_2815623739881178618[11] = 0;
   out_2815623739881178618[12] = 0;
   out_2815623739881178618[13] = 0;
   out_2815623739881178618[14] = 0;
   out_2815623739881178618[15] = 0;
   out_2815623739881178618[16] = 0;
   out_2815623739881178618[17] = 0;
   out_2815623739881178618[18] = 0;
   out_2815623739881178618[19] = 0;
   out_2815623739881178618[20] = 0;
   out_2815623739881178618[21] = 0;
   out_2815623739881178618[22] = 0;
   out_2815623739881178618[23] = 0;
   out_2815623739881178618[24] = 0;
   out_2815623739881178618[25] = 1;
   out_2815623739881178618[26] = 0;
   out_2815623739881178618[27] = 0;
   out_2815623739881178618[28] = 0;
   out_2815623739881178618[29] = 0;
   out_2815623739881178618[30] = 0;
   out_2815623739881178618[31] = 0;
   out_2815623739881178618[32] = 0;
   out_2815623739881178618[33] = 0;
   out_2815623739881178618[34] = 0;
   out_2815623739881178618[35] = 0;
   out_2815623739881178618[36] = 0;
   out_2815623739881178618[37] = 0;
   out_2815623739881178618[38] = 0;
   out_2815623739881178618[39] = 0;
   out_2815623739881178618[40] = 0;
   out_2815623739881178618[41] = 0;
   out_2815623739881178618[42] = 0;
   out_2815623739881178618[43] = 0;
   out_2815623739881178618[44] = 1;
   out_2815623739881178618[45] = 0;
   out_2815623739881178618[46] = 0;
   out_2815623739881178618[47] = 0;
   out_2815623739881178618[48] = 0;
   out_2815623739881178618[49] = 0;
   out_2815623739881178618[50] = 0;
   out_2815623739881178618[51] = 0;
   out_2815623739881178618[52] = 0;
   out_2815623739881178618[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_7447866501727851137) {
  err_fun(nom_x, delta_x, out_7447866501727851137);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7785789678703544914) {
  inv_err_fun(nom_x, true_x, out_7785789678703544914);
}
void pose_H_mod_fun(double *state, double *out_6563854452821526323) {
  H_mod_fun(state, out_6563854452821526323);
}
void pose_f_fun(double *state, double dt, double *out_2793828474143512039) {
  f_fun(state,  dt, out_2793828474143512039);
}
void pose_F_fun(double *state, double dt, double *out_8412636674745133020) {
  F_fun(state,  dt, out_8412636674745133020);
}
void pose_h_4(double *state, double *unused, double *out_7926877625634424788) {
  h_4(state, unused, out_7926877625634424788);
}
void pose_H_4(double *state, double *unused, double *out_2380507213236295019) {
  H_4(state, unused, out_2380507213236295019);
}
void pose_h_10(double *state, double *unused, double *out_361688692053864160) {
  h_10(state, unused, out_361688692053864160);
}
void pose_H_10(double *state, double *unused, double *out_1121535886534975882) {
  H_10(state, unused, out_1121535886534975882);
}
void pose_h_13(double *state, double *unused, double *out_8606522882325995262) {
  h_13(state, unused, out_8606522882325995262);
}
void pose_H_13(double *state, double *unused, double *out_831766612096037782) {
  H_13(state, unused, out_831766612096037782);
}
void pose_h_14(double *state, double *unused, double *out_805342008965213067) {
  h_14(state, unused, out_805342008965213067);
}
void pose_H_14(double *state, double *unused, double *out_2815623739881178618) {
  H_14(state, unused, out_2815623739881178618);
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
