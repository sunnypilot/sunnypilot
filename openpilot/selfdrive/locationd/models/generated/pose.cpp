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
void err_fun(double *nom_x, double *delta_x, double *out_950811045176085071) {
   out_950811045176085071[0] = delta_x[0] + nom_x[0];
   out_950811045176085071[1] = delta_x[1] + nom_x[1];
   out_950811045176085071[2] = delta_x[2] + nom_x[2];
   out_950811045176085071[3] = delta_x[3] + nom_x[3];
   out_950811045176085071[4] = delta_x[4] + nom_x[4];
   out_950811045176085071[5] = delta_x[5] + nom_x[5];
   out_950811045176085071[6] = delta_x[6] + nom_x[6];
   out_950811045176085071[7] = delta_x[7] + nom_x[7];
   out_950811045176085071[8] = delta_x[8] + nom_x[8];
   out_950811045176085071[9] = delta_x[9] + nom_x[9];
   out_950811045176085071[10] = delta_x[10] + nom_x[10];
   out_950811045176085071[11] = delta_x[11] + nom_x[11];
   out_950811045176085071[12] = delta_x[12] + nom_x[12];
   out_950811045176085071[13] = delta_x[13] + nom_x[13];
   out_950811045176085071[14] = delta_x[14] + nom_x[14];
   out_950811045176085071[15] = delta_x[15] + nom_x[15];
   out_950811045176085071[16] = delta_x[16] + nom_x[16];
   out_950811045176085071[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_8124414794224248656) {
   out_8124414794224248656[0] = -nom_x[0] + true_x[0];
   out_8124414794224248656[1] = -nom_x[1] + true_x[1];
   out_8124414794224248656[2] = -nom_x[2] + true_x[2];
   out_8124414794224248656[3] = -nom_x[3] + true_x[3];
   out_8124414794224248656[4] = -nom_x[4] + true_x[4];
   out_8124414794224248656[5] = -nom_x[5] + true_x[5];
   out_8124414794224248656[6] = -nom_x[6] + true_x[6];
   out_8124414794224248656[7] = -nom_x[7] + true_x[7];
   out_8124414794224248656[8] = -nom_x[8] + true_x[8];
   out_8124414794224248656[9] = -nom_x[9] + true_x[9];
   out_8124414794224248656[10] = -nom_x[10] + true_x[10];
   out_8124414794224248656[11] = -nom_x[11] + true_x[11];
   out_8124414794224248656[12] = -nom_x[12] + true_x[12];
   out_8124414794224248656[13] = -nom_x[13] + true_x[13];
   out_8124414794224248656[14] = -nom_x[14] + true_x[14];
   out_8124414794224248656[15] = -nom_x[15] + true_x[15];
   out_8124414794224248656[16] = -nom_x[16] + true_x[16];
   out_8124414794224248656[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_5091192774421596936) {
   out_5091192774421596936[0] = 1.0;
   out_5091192774421596936[1] = 0.0;
   out_5091192774421596936[2] = 0.0;
   out_5091192774421596936[3] = 0.0;
   out_5091192774421596936[4] = 0.0;
   out_5091192774421596936[5] = 0.0;
   out_5091192774421596936[6] = 0.0;
   out_5091192774421596936[7] = 0.0;
   out_5091192774421596936[8] = 0.0;
   out_5091192774421596936[9] = 0.0;
   out_5091192774421596936[10] = 0.0;
   out_5091192774421596936[11] = 0.0;
   out_5091192774421596936[12] = 0.0;
   out_5091192774421596936[13] = 0.0;
   out_5091192774421596936[14] = 0.0;
   out_5091192774421596936[15] = 0.0;
   out_5091192774421596936[16] = 0.0;
   out_5091192774421596936[17] = 0.0;
   out_5091192774421596936[18] = 0.0;
   out_5091192774421596936[19] = 1.0;
   out_5091192774421596936[20] = 0.0;
   out_5091192774421596936[21] = 0.0;
   out_5091192774421596936[22] = 0.0;
   out_5091192774421596936[23] = 0.0;
   out_5091192774421596936[24] = 0.0;
   out_5091192774421596936[25] = 0.0;
   out_5091192774421596936[26] = 0.0;
   out_5091192774421596936[27] = 0.0;
   out_5091192774421596936[28] = 0.0;
   out_5091192774421596936[29] = 0.0;
   out_5091192774421596936[30] = 0.0;
   out_5091192774421596936[31] = 0.0;
   out_5091192774421596936[32] = 0.0;
   out_5091192774421596936[33] = 0.0;
   out_5091192774421596936[34] = 0.0;
   out_5091192774421596936[35] = 0.0;
   out_5091192774421596936[36] = 0.0;
   out_5091192774421596936[37] = 0.0;
   out_5091192774421596936[38] = 1.0;
   out_5091192774421596936[39] = 0.0;
   out_5091192774421596936[40] = 0.0;
   out_5091192774421596936[41] = 0.0;
   out_5091192774421596936[42] = 0.0;
   out_5091192774421596936[43] = 0.0;
   out_5091192774421596936[44] = 0.0;
   out_5091192774421596936[45] = 0.0;
   out_5091192774421596936[46] = 0.0;
   out_5091192774421596936[47] = 0.0;
   out_5091192774421596936[48] = 0.0;
   out_5091192774421596936[49] = 0.0;
   out_5091192774421596936[50] = 0.0;
   out_5091192774421596936[51] = 0.0;
   out_5091192774421596936[52] = 0.0;
   out_5091192774421596936[53] = 0.0;
   out_5091192774421596936[54] = 0.0;
   out_5091192774421596936[55] = 0.0;
   out_5091192774421596936[56] = 0.0;
   out_5091192774421596936[57] = 1.0;
   out_5091192774421596936[58] = 0.0;
   out_5091192774421596936[59] = 0.0;
   out_5091192774421596936[60] = 0.0;
   out_5091192774421596936[61] = 0.0;
   out_5091192774421596936[62] = 0.0;
   out_5091192774421596936[63] = 0.0;
   out_5091192774421596936[64] = 0.0;
   out_5091192774421596936[65] = 0.0;
   out_5091192774421596936[66] = 0.0;
   out_5091192774421596936[67] = 0.0;
   out_5091192774421596936[68] = 0.0;
   out_5091192774421596936[69] = 0.0;
   out_5091192774421596936[70] = 0.0;
   out_5091192774421596936[71] = 0.0;
   out_5091192774421596936[72] = 0.0;
   out_5091192774421596936[73] = 0.0;
   out_5091192774421596936[74] = 0.0;
   out_5091192774421596936[75] = 0.0;
   out_5091192774421596936[76] = 1.0;
   out_5091192774421596936[77] = 0.0;
   out_5091192774421596936[78] = 0.0;
   out_5091192774421596936[79] = 0.0;
   out_5091192774421596936[80] = 0.0;
   out_5091192774421596936[81] = 0.0;
   out_5091192774421596936[82] = 0.0;
   out_5091192774421596936[83] = 0.0;
   out_5091192774421596936[84] = 0.0;
   out_5091192774421596936[85] = 0.0;
   out_5091192774421596936[86] = 0.0;
   out_5091192774421596936[87] = 0.0;
   out_5091192774421596936[88] = 0.0;
   out_5091192774421596936[89] = 0.0;
   out_5091192774421596936[90] = 0.0;
   out_5091192774421596936[91] = 0.0;
   out_5091192774421596936[92] = 0.0;
   out_5091192774421596936[93] = 0.0;
   out_5091192774421596936[94] = 0.0;
   out_5091192774421596936[95] = 1.0;
   out_5091192774421596936[96] = 0.0;
   out_5091192774421596936[97] = 0.0;
   out_5091192774421596936[98] = 0.0;
   out_5091192774421596936[99] = 0.0;
   out_5091192774421596936[100] = 0.0;
   out_5091192774421596936[101] = 0.0;
   out_5091192774421596936[102] = 0.0;
   out_5091192774421596936[103] = 0.0;
   out_5091192774421596936[104] = 0.0;
   out_5091192774421596936[105] = 0.0;
   out_5091192774421596936[106] = 0.0;
   out_5091192774421596936[107] = 0.0;
   out_5091192774421596936[108] = 0.0;
   out_5091192774421596936[109] = 0.0;
   out_5091192774421596936[110] = 0.0;
   out_5091192774421596936[111] = 0.0;
   out_5091192774421596936[112] = 0.0;
   out_5091192774421596936[113] = 0.0;
   out_5091192774421596936[114] = 1.0;
   out_5091192774421596936[115] = 0.0;
   out_5091192774421596936[116] = 0.0;
   out_5091192774421596936[117] = 0.0;
   out_5091192774421596936[118] = 0.0;
   out_5091192774421596936[119] = 0.0;
   out_5091192774421596936[120] = 0.0;
   out_5091192774421596936[121] = 0.0;
   out_5091192774421596936[122] = 0.0;
   out_5091192774421596936[123] = 0.0;
   out_5091192774421596936[124] = 0.0;
   out_5091192774421596936[125] = 0.0;
   out_5091192774421596936[126] = 0.0;
   out_5091192774421596936[127] = 0.0;
   out_5091192774421596936[128] = 0.0;
   out_5091192774421596936[129] = 0.0;
   out_5091192774421596936[130] = 0.0;
   out_5091192774421596936[131] = 0.0;
   out_5091192774421596936[132] = 0.0;
   out_5091192774421596936[133] = 1.0;
   out_5091192774421596936[134] = 0.0;
   out_5091192774421596936[135] = 0.0;
   out_5091192774421596936[136] = 0.0;
   out_5091192774421596936[137] = 0.0;
   out_5091192774421596936[138] = 0.0;
   out_5091192774421596936[139] = 0.0;
   out_5091192774421596936[140] = 0.0;
   out_5091192774421596936[141] = 0.0;
   out_5091192774421596936[142] = 0.0;
   out_5091192774421596936[143] = 0.0;
   out_5091192774421596936[144] = 0.0;
   out_5091192774421596936[145] = 0.0;
   out_5091192774421596936[146] = 0.0;
   out_5091192774421596936[147] = 0.0;
   out_5091192774421596936[148] = 0.0;
   out_5091192774421596936[149] = 0.0;
   out_5091192774421596936[150] = 0.0;
   out_5091192774421596936[151] = 0.0;
   out_5091192774421596936[152] = 1.0;
   out_5091192774421596936[153] = 0.0;
   out_5091192774421596936[154] = 0.0;
   out_5091192774421596936[155] = 0.0;
   out_5091192774421596936[156] = 0.0;
   out_5091192774421596936[157] = 0.0;
   out_5091192774421596936[158] = 0.0;
   out_5091192774421596936[159] = 0.0;
   out_5091192774421596936[160] = 0.0;
   out_5091192774421596936[161] = 0.0;
   out_5091192774421596936[162] = 0.0;
   out_5091192774421596936[163] = 0.0;
   out_5091192774421596936[164] = 0.0;
   out_5091192774421596936[165] = 0.0;
   out_5091192774421596936[166] = 0.0;
   out_5091192774421596936[167] = 0.0;
   out_5091192774421596936[168] = 0.0;
   out_5091192774421596936[169] = 0.0;
   out_5091192774421596936[170] = 0.0;
   out_5091192774421596936[171] = 1.0;
   out_5091192774421596936[172] = 0.0;
   out_5091192774421596936[173] = 0.0;
   out_5091192774421596936[174] = 0.0;
   out_5091192774421596936[175] = 0.0;
   out_5091192774421596936[176] = 0.0;
   out_5091192774421596936[177] = 0.0;
   out_5091192774421596936[178] = 0.0;
   out_5091192774421596936[179] = 0.0;
   out_5091192774421596936[180] = 0.0;
   out_5091192774421596936[181] = 0.0;
   out_5091192774421596936[182] = 0.0;
   out_5091192774421596936[183] = 0.0;
   out_5091192774421596936[184] = 0.0;
   out_5091192774421596936[185] = 0.0;
   out_5091192774421596936[186] = 0.0;
   out_5091192774421596936[187] = 0.0;
   out_5091192774421596936[188] = 0.0;
   out_5091192774421596936[189] = 0.0;
   out_5091192774421596936[190] = 1.0;
   out_5091192774421596936[191] = 0.0;
   out_5091192774421596936[192] = 0.0;
   out_5091192774421596936[193] = 0.0;
   out_5091192774421596936[194] = 0.0;
   out_5091192774421596936[195] = 0.0;
   out_5091192774421596936[196] = 0.0;
   out_5091192774421596936[197] = 0.0;
   out_5091192774421596936[198] = 0.0;
   out_5091192774421596936[199] = 0.0;
   out_5091192774421596936[200] = 0.0;
   out_5091192774421596936[201] = 0.0;
   out_5091192774421596936[202] = 0.0;
   out_5091192774421596936[203] = 0.0;
   out_5091192774421596936[204] = 0.0;
   out_5091192774421596936[205] = 0.0;
   out_5091192774421596936[206] = 0.0;
   out_5091192774421596936[207] = 0.0;
   out_5091192774421596936[208] = 0.0;
   out_5091192774421596936[209] = 1.0;
   out_5091192774421596936[210] = 0.0;
   out_5091192774421596936[211] = 0.0;
   out_5091192774421596936[212] = 0.0;
   out_5091192774421596936[213] = 0.0;
   out_5091192774421596936[214] = 0.0;
   out_5091192774421596936[215] = 0.0;
   out_5091192774421596936[216] = 0.0;
   out_5091192774421596936[217] = 0.0;
   out_5091192774421596936[218] = 0.0;
   out_5091192774421596936[219] = 0.0;
   out_5091192774421596936[220] = 0.0;
   out_5091192774421596936[221] = 0.0;
   out_5091192774421596936[222] = 0.0;
   out_5091192774421596936[223] = 0.0;
   out_5091192774421596936[224] = 0.0;
   out_5091192774421596936[225] = 0.0;
   out_5091192774421596936[226] = 0.0;
   out_5091192774421596936[227] = 0.0;
   out_5091192774421596936[228] = 1.0;
   out_5091192774421596936[229] = 0.0;
   out_5091192774421596936[230] = 0.0;
   out_5091192774421596936[231] = 0.0;
   out_5091192774421596936[232] = 0.0;
   out_5091192774421596936[233] = 0.0;
   out_5091192774421596936[234] = 0.0;
   out_5091192774421596936[235] = 0.0;
   out_5091192774421596936[236] = 0.0;
   out_5091192774421596936[237] = 0.0;
   out_5091192774421596936[238] = 0.0;
   out_5091192774421596936[239] = 0.0;
   out_5091192774421596936[240] = 0.0;
   out_5091192774421596936[241] = 0.0;
   out_5091192774421596936[242] = 0.0;
   out_5091192774421596936[243] = 0.0;
   out_5091192774421596936[244] = 0.0;
   out_5091192774421596936[245] = 0.0;
   out_5091192774421596936[246] = 0.0;
   out_5091192774421596936[247] = 1.0;
   out_5091192774421596936[248] = 0.0;
   out_5091192774421596936[249] = 0.0;
   out_5091192774421596936[250] = 0.0;
   out_5091192774421596936[251] = 0.0;
   out_5091192774421596936[252] = 0.0;
   out_5091192774421596936[253] = 0.0;
   out_5091192774421596936[254] = 0.0;
   out_5091192774421596936[255] = 0.0;
   out_5091192774421596936[256] = 0.0;
   out_5091192774421596936[257] = 0.0;
   out_5091192774421596936[258] = 0.0;
   out_5091192774421596936[259] = 0.0;
   out_5091192774421596936[260] = 0.0;
   out_5091192774421596936[261] = 0.0;
   out_5091192774421596936[262] = 0.0;
   out_5091192774421596936[263] = 0.0;
   out_5091192774421596936[264] = 0.0;
   out_5091192774421596936[265] = 0.0;
   out_5091192774421596936[266] = 1.0;
   out_5091192774421596936[267] = 0.0;
   out_5091192774421596936[268] = 0.0;
   out_5091192774421596936[269] = 0.0;
   out_5091192774421596936[270] = 0.0;
   out_5091192774421596936[271] = 0.0;
   out_5091192774421596936[272] = 0.0;
   out_5091192774421596936[273] = 0.0;
   out_5091192774421596936[274] = 0.0;
   out_5091192774421596936[275] = 0.0;
   out_5091192774421596936[276] = 0.0;
   out_5091192774421596936[277] = 0.0;
   out_5091192774421596936[278] = 0.0;
   out_5091192774421596936[279] = 0.0;
   out_5091192774421596936[280] = 0.0;
   out_5091192774421596936[281] = 0.0;
   out_5091192774421596936[282] = 0.0;
   out_5091192774421596936[283] = 0.0;
   out_5091192774421596936[284] = 0.0;
   out_5091192774421596936[285] = 1.0;
   out_5091192774421596936[286] = 0.0;
   out_5091192774421596936[287] = 0.0;
   out_5091192774421596936[288] = 0.0;
   out_5091192774421596936[289] = 0.0;
   out_5091192774421596936[290] = 0.0;
   out_5091192774421596936[291] = 0.0;
   out_5091192774421596936[292] = 0.0;
   out_5091192774421596936[293] = 0.0;
   out_5091192774421596936[294] = 0.0;
   out_5091192774421596936[295] = 0.0;
   out_5091192774421596936[296] = 0.0;
   out_5091192774421596936[297] = 0.0;
   out_5091192774421596936[298] = 0.0;
   out_5091192774421596936[299] = 0.0;
   out_5091192774421596936[300] = 0.0;
   out_5091192774421596936[301] = 0.0;
   out_5091192774421596936[302] = 0.0;
   out_5091192774421596936[303] = 0.0;
   out_5091192774421596936[304] = 1.0;
   out_5091192774421596936[305] = 0.0;
   out_5091192774421596936[306] = 0.0;
   out_5091192774421596936[307] = 0.0;
   out_5091192774421596936[308] = 0.0;
   out_5091192774421596936[309] = 0.0;
   out_5091192774421596936[310] = 0.0;
   out_5091192774421596936[311] = 0.0;
   out_5091192774421596936[312] = 0.0;
   out_5091192774421596936[313] = 0.0;
   out_5091192774421596936[314] = 0.0;
   out_5091192774421596936[315] = 0.0;
   out_5091192774421596936[316] = 0.0;
   out_5091192774421596936[317] = 0.0;
   out_5091192774421596936[318] = 0.0;
   out_5091192774421596936[319] = 0.0;
   out_5091192774421596936[320] = 0.0;
   out_5091192774421596936[321] = 0.0;
   out_5091192774421596936[322] = 0.0;
   out_5091192774421596936[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_689295325467725276) {
   out_689295325467725276[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_689295325467725276[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_689295325467725276[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_689295325467725276[3] = dt*state[12] + state[3];
   out_689295325467725276[4] = dt*state[13] + state[4];
   out_689295325467725276[5] = dt*state[14] + state[5];
   out_689295325467725276[6] = state[6];
   out_689295325467725276[7] = state[7];
   out_689295325467725276[8] = state[8];
   out_689295325467725276[9] = state[9];
   out_689295325467725276[10] = state[10];
   out_689295325467725276[11] = state[11];
   out_689295325467725276[12] = state[12];
   out_689295325467725276[13] = state[13];
   out_689295325467725276[14] = state[14];
   out_689295325467725276[15] = state[15];
   out_689295325467725276[16] = state[16];
   out_689295325467725276[17] = state[17];
}
void F_fun(double *state, double dt, double *out_568098559991050065) {
   out_568098559991050065[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_568098559991050065[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_568098559991050065[2] = 0;
   out_568098559991050065[3] = 0;
   out_568098559991050065[4] = 0;
   out_568098559991050065[5] = 0;
   out_568098559991050065[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_568098559991050065[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_568098559991050065[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_568098559991050065[9] = 0;
   out_568098559991050065[10] = 0;
   out_568098559991050065[11] = 0;
   out_568098559991050065[12] = 0;
   out_568098559991050065[13] = 0;
   out_568098559991050065[14] = 0;
   out_568098559991050065[15] = 0;
   out_568098559991050065[16] = 0;
   out_568098559991050065[17] = 0;
   out_568098559991050065[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_568098559991050065[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_568098559991050065[20] = 0;
   out_568098559991050065[21] = 0;
   out_568098559991050065[22] = 0;
   out_568098559991050065[23] = 0;
   out_568098559991050065[24] = 0;
   out_568098559991050065[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_568098559991050065[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_568098559991050065[27] = 0;
   out_568098559991050065[28] = 0;
   out_568098559991050065[29] = 0;
   out_568098559991050065[30] = 0;
   out_568098559991050065[31] = 0;
   out_568098559991050065[32] = 0;
   out_568098559991050065[33] = 0;
   out_568098559991050065[34] = 0;
   out_568098559991050065[35] = 0;
   out_568098559991050065[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_568098559991050065[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_568098559991050065[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_568098559991050065[39] = 0;
   out_568098559991050065[40] = 0;
   out_568098559991050065[41] = 0;
   out_568098559991050065[42] = 0;
   out_568098559991050065[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_568098559991050065[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_568098559991050065[45] = 0;
   out_568098559991050065[46] = 0;
   out_568098559991050065[47] = 0;
   out_568098559991050065[48] = 0;
   out_568098559991050065[49] = 0;
   out_568098559991050065[50] = 0;
   out_568098559991050065[51] = 0;
   out_568098559991050065[52] = 0;
   out_568098559991050065[53] = 0;
   out_568098559991050065[54] = 0;
   out_568098559991050065[55] = 0;
   out_568098559991050065[56] = 0;
   out_568098559991050065[57] = 1;
   out_568098559991050065[58] = 0;
   out_568098559991050065[59] = 0;
   out_568098559991050065[60] = 0;
   out_568098559991050065[61] = 0;
   out_568098559991050065[62] = 0;
   out_568098559991050065[63] = 0;
   out_568098559991050065[64] = 0;
   out_568098559991050065[65] = 0;
   out_568098559991050065[66] = dt;
   out_568098559991050065[67] = 0;
   out_568098559991050065[68] = 0;
   out_568098559991050065[69] = 0;
   out_568098559991050065[70] = 0;
   out_568098559991050065[71] = 0;
   out_568098559991050065[72] = 0;
   out_568098559991050065[73] = 0;
   out_568098559991050065[74] = 0;
   out_568098559991050065[75] = 0;
   out_568098559991050065[76] = 1;
   out_568098559991050065[77] = 0;
   out_568098559991050065[78] = 0;
   out_568098559991050065[79] = 0;
   out_568098559991050065[80] = 0;
   out_568098559991050065[81] = 0;
   out_568098559991050065[82] = 0;
   out_568098559991050065[83] = 0;
   out_568098559991050065[84] = 0;
   out_568098559991050065[85] = dt;
   out_568098559991050065[86] = 0;
   out_568098559991050065[87] = 0;
   out_568098559991050065[88] = 0;
   out_568098559991050065[89] = 0;
   out_568098559991050065[90] = 0;
   out_568098559991050065[91] = 0;
   out_568098559991050065[92] = 0;
   out_568098559991050065[93] = 0;
   out_568098559991050065[94] = 0;
   out_568098559991050065[95] = 1;
   out_568098559991050065[96] = 0;
   out_568098559991050065[97] = 0;
   out_568098559991050065[98] = 0;
   out_568098559991050065[99] = 0;
   out_568098559991050065[100] = 0;
   out_568098559991050065[101] = 0;
   out_568098559991050065[102] = 0;
   out_568098559991050065[103] = 0;
   out_568098559991050065[104] = dt;
   out_568098559991050065[105] = 0;
   out_568098559991050065[106] = 0;
   out_568098559991050065[107] = 0;
   out_568098559991050065[108] = 0;
   out_568098559991050065[109] = 0;
   out_568098559991050065[110] = 0;
   out_568098559991050065[111] = 0;
   out_568098559991050065[112] = 0;
   out_568098559991050065[113] = 0;
   out_568098559991050065[114] = 1;
   out_568098559991050065[115] = 0;
   out_568098559991050065[116] = 0;
   out_568098559991050065[117] = 0;
   out_568098559991050065[118] = 0;
   out_568098559991050065[119] = 0;
   out_568098559991050065[120] = 0;
   out_568098559991050065[121] = 0;
   out_568098559991050065[122] = 0;
   out_568098559991050065[123] = 0;
   out_568098559991050065[124] = 0;
   out_568098559991050065[125] = 0;
   out_568098559991050065[126] = 0;
   out_568098559991050065[127] = 0;
   out_568098559991050065[128] = 0;
   out_568098559991050065[129] = 0;
   out_568098559991050065[130] = 0;
   out_568098559991050065[131] = 0;
   out_568098559991050065[132] = 0;
   out_568098559991050065[133] = 1;
   out_568098559991050065[134] = 0;
   out_568098559991050065[135] = 0;
   out_568098559991050065[136] = 0;
   out_568098559991050065[137] = 0;
   out_568098559991050065[138] = 0;
   out_568098559991050065[139] = 0;
   out_568098559991050065[140] = 0;
   out_568098559991050065[141] = 0;
   out_568098559991050065[142] = 0;
   out_568098559991050065[143] = 0;
   out_568098559991050065[144] = 0;
   out_568098559991050065[145] = 0;
   out_568098559991050065[146] = 0;
   out_568098559991050065[147] = 0;
   out_568098559991050065[148] = 0;
   out_568098559991050065[149] = 0;
   out_568098559991050065[150] = 0;
   out_568098559991050065[151] = 0;
   out_568098559991050065[152] = 1;
   out_568098559991050065[153] = 0;
   out_568098559991050065[154] = 0;
   out_568098559991050065[155] = 0;
   out_568098559991050065[156] = 0;
   out_568098559991050065[157] = 0;
   out_568098559991050065[158] = 0;
   out_568098559991050065[159] = 0;
   out_568098559991050065[160] = 0;
   out_568098559991050065[161] = 0;
   out_568098559991050065[162] = 0;
   out_568098559991050065[163] = 0;
   out_568098559991050065[164] = 0;
   out_568098559991050065[165] = 0;
   out_568098559991050065[166] = 0;
   out_568098559991050065[167] = 0;
   out_568098559991050065[168] = 0;
   out_568098559991050065[169] = 0;
   out_568098559991050065[170] = 0;
   out_568098559991050065[171] = 1;
   out_568098559991050065[172] = 0;
   out_568098559991050065[173] = 0;
   out_568098559991050065[174] = 0;
   out_568098559991050065[175] = 0;
   out_568098559991050065[176] = 0;
   out_568098559991050065[177] = 0;
   out_568098559991050065[178] = 0;
   out_568098559991050065[179] = 0;
   out_568098559991050065[180] = 0;
   out_568098559991050065[181] = 0;
   out_568098559991050065[182] = 0;
   out_568098559991050065[183] = 0;
   out_568098559991050065[184] = 0;
   out_568098559991050065[185] = 0;
   out_568098559991050065[186] = 0;
   out_568098559991050065[187] = 0;
   out_568098559991050065[188] = 0;
   out_568098559991050065[189] = 0;
   out_568098559991050065[190] = 1;
   out_568098559991050065[191] = 0;
   out_568098559991050065[192] = 0;
   out_568098559991050065[193] = 0;
   out_568098559991050065[194] = 0;
   out_568098559991050065[195] = 0;
   out_568098559991050065[196] = 0;
   out_568098559991050065[197] = 0;
   out_568098559991050065[198] = 0;
   out_568098559991050065[199] = 0;
   out_568098559991050065[200] = 0;
   out_568098559991050065[201] = 0;
   out_568098559991050065[202] = 0;
   out_568098559991050065[203] = 0;
   out_568098559991050065[204] = 0;
   out_568098559991050065[205] = 0;
   out_568098559991050065[206] = 0;
   out_568098559991050065[207] = 0;
   out_568098559991050065[208] = 0;
   out_568098559991050065[209] = 1;
   out_568098559991050065[210] = 0;
   out_568098559991050065[211] = 0;
   out_568098559991050065[212] = 0;
   out_568098559991050065[213] = 0;
   out_568098559991050065[214] = 0;
   out_568098559991050065[215] = 0;
   out_568098559991050065[216] = 0;
   out_568098559991050065[217] = 0;
   out_568098559991050065[218] = 0;
   out_568098559991050065[219] = 0;
   out_568098559991050065[220] = 0;
   out_568098559991050065[221] = 0;
   out_568098559991050065[222] = 0;
   out_568098559991050065[223] = 0;
   out_568098559991050065[224] = 0;
   out_568098559991050065[225] = 0;
   out_568098559991050065[226] = 0;
   out_568098559991050065[227] = 0;
   out_568098559991050065[228] = 1;
   out_568098559991050065[229] = 0;
   out_568098559991050065[230] = 0;
   out_568098559991050065[231] = 0;
   out_568098559991050065[232] = 0;
   out_568098559991050065[233] = 0;
   out_568098559991050065[234] = 0;
   out_568098559991050065[235] = 0;
   out_568098559991050065[236] = 0;
   out_568098559991050065[237] = 0;
   out_568098559991050065[238] = 0;
   out_568098559991050065[239] = 0;
   out_568098559991050065[240] = 0;
   out_568098559991050065[241] = 0;
   out_568098559991050065[242] = 0;
   out_568098559991050065[243] = 0;
   out_568098559991050065[244] = 0;
   out_568098559991050065[245] = 0;
   out_568098559991050065[246] = 0;
   out_568098559991050065[247] = 1;
   out_568098559991050065[248] = 0;
   out_568098559991050065[249] = 0;
   out_568098559991050065[250] = 0;
   out_568098559991050065[251] = 0;
   out_568098559991050065[252] = 0;
   out_568098559991050065[253] = 0;
   out_568098559991050065[254] = 0;
   out_568098559991050065[255] = 0;
   out_568098559991050065[256] = 0;
   out_568098559991050065[257] = 0;
   out_568098559991050065[258] = 0;
   out_568098559991050065[259] = 0;
   out_568098559991050065[260] = 0;
   out_568098559991050065[261] = 0;
   out_568098559991050065[262] = 0;
   out_568098559991050065[263] = 0;
   out_568098559991050065[264] = 0;
   out_568098559991050065[265] = 0;
   out_568098559991050065[266] = 1;
   out_568098559991050065[267] = 0;
   out_568098559991050065[268] = 0;
   out_568098559991050065[269] = 0;
   out_568098559991050065[270] = 0;
   out_568098559991050065[271] = 0;
   out_568098559991050065[272] = 0;
   out_568098559991050065[273] = 0;
   out_568098559991050065[274] = 0;
   out_568098559991050065[275] = 0;
   out_568098559991050065[276] = 0;
   out_568098559991050065[277] = 0;
   out_568098559991050065[278] = 0;
   out_568098559991050065[279] = 0;
   out_568098559991050065[280] = 0;
   out_568098559991050065[281] = 0;
   out_568098559991050065[282] = 0;
   out_568098559991050065[283] = 0;
   out_568098559991050065[284] = 0;
   out_568098559991050065[285] = 1;
   out_568098559991050065[286] = 0;
   out_568098559991050065[287] = 0;
   out_568098559991050065[288] = 0;
   out_568098559991050065[289] = 0;
   out_568098559991050065[290] = 0;
   out_568098559991050065[291] = 0;
   out_568098559991050065[292] = 0;
   out_568098559991050065[293] = 0;
   out_568098559991050065[294] = 0;
   out_568098559991050065[295] = 0;
   out_568098559991050065[296] = 0;
   out_568098559991050065[297] = 0;
   out_568098559991050065[298] = 0;
   out_568098559991050065[299] = 0;
   out_568098559991050065[300] = 0;
   out_568098559991050065[301] = 0;
   out_568098559991050065[302] = 0;
   out_568098559991050065[303] = 0;
   out_568098559991050065[304] = 1;
   out_568098559991050065[305] = 0;
   out_568098559991050065[306] = 0;
   out_568098559991050065[307] = 0;
   out_568098559991050065[308] = 0;
   out_568098559991050065[309] = 0;
   out_568098559991050065[310] = 0;
   out_568098559991050065[311] = 0;
   out_568098559991050065[312] = 0;
   out_568098559991050065[313] = 0;
   out_568098559991050065[314] = 0;
   out_568098559991050065[315] = 0;
   out_568098559991050065[316] = 0;
   out_568098559991050065[317] = 0;
   out_568098559991050065[318] = 0;
   out_568098559991050065[319] = 0;
   out_568098559991050065[320] = 0;
   out_568098559991050065[321] = 0;
   out_568098559991050065[322] = 0;
   out_568098559991050065[323] = 1;
}
void h_4(double *state, double *unused, double *out_1793178502310491541) {
   out_1793178502310491541[0] = state[6] + state[9];
   out_1793178502310491541[1] = state[7] + state[10];
   out_1793178502310491541[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_7507469492535995959) {
   out_7507469492535995959[0] = 0;
   out_7507469492535995959[1] = 0;
   out_7507469492535995959[2] = 0;
   out_7507469492535995959[3] = 0;
   out_7507469492535995959[4] = 0;
   out_7507469492535995959[5] = 0;
   out_7507469492535995959[6] = 1;
   out_7507469492535995959[7] = 0;
   out_7507469492535995959[8] = 0;
   out_7507469492535995959[9] = 1;
   out_7507469492535995959[10] = 0;
   out_7507469492535995959[11] = 0;
   out_7507469492535995959[12] = 0;
   out_7507469492535995959[13] = 0;
   out_7507469492535995959[14] = 0;
   out_7507469492535995959[15] = 0;
   out_7507469492535995959[16] = 0;
   out_7507469492535995959[17] = 0;
   out_7507469492535995959[18] = 0;
   out_7507469492535995959[19] = 0;
   out_7507469492535995959[20] = 0;
   out_7507469492535995959[21] = 0;
   out_7507469492535995959[22] = 0;
   out_7507469492535995959[23] = 0;
   out_7507469492535995959[24] = 0;
   out_7507469492535995959[25] = 1;
   out_7507469492535995959[26] = 0;
   out_7507469492535995959[27] = 0;
   out_7507469492535995959[28] = 1;
   out_7507469492535995959[29] = 0;
   out_7507469492535995959[30] = 0;
   out_7507469492535995959[31] = 0;
   out_7507469492535995959[32] = 0;
   out_7507469492535995959[33] = 0;
   out_7507469492535995959[34] = 0;
   out_7507469492535995959[35] = 0;
   out_7507469492535995959[36] = 0;
   out_7507469492535995959[37] = 0;
   out_7507469492535995959[38] = 0;
   out_7507469492535995959[39] = 0;
   out_7507469492535995959[40] = 0;
   out_7507469492535995959[41] = 0;
   out_7507469492535995959[42] = 0;
   out_7507469492535995959[43] = 0;
   out_7507469492535995959[44] = 1;
   out_7507469492535995959[45] = 0;
   out_7507469492535995959[46] = 0;
   out_7507469492535995959[47] = 1;
   out_7507469492535995959[48] = 0;
   out_7507469492535995959[49] = 0;
   out_7507469492535995959[50] = 0;
   out_7507469492535995959[51] = 0;
   out_7507469492535995959[52] = 0;
   out_7507469492535995959[53] = 0;
}
void h_10(double *state, double *unused, double *out_8626208071814118839) {
   out_8626208071814118839[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_8626208071814118839[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_8626208071814118839[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_6762933614441502892) {
   out_6762933614441502892[0] = 0;
   out_6762933614441502892[1] = 9.8100000000000005*cos(state[1]);
   out_6762933614441502892[2] = 0;
   out_6762933614441502892[3] = 0;
   out_6762933614441502892[4] = -state[8];
   out_6762933614441502892[5] = state[7];
   out_6762933614441502892[6] = 0;
   out_6762933614441502892[7] = state[5];
   out_6762933614441502892[8] = -state[4];
   out_6762933614441502892[9] = 0;
   out_6762933614441502892[10] = 0;
   out_6762933614441502892[11] = 0;
   out_6762933614441502892[12] = 1;
   out_6762933614441502892[13] = 0;
   out_6762933614441502892[14] = 0;
   out_6762933614441502892[15] = 1;
   out_6762933614441502892[16] = 0;
   out_6762933614441502892[17] = 0;
   out_6762933614441502892[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_6762933614441502892[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_6762933614441502892[20] = 0;
   out_6762933614441502892[21] = state[8];
   out_6762933614441502892[22] = 0;
   out_6762933614441502892[23] = -state[6];
   out_6762933614441502892[24] = -state[5];
   out_6762933614441502892[25] = 0;
   out_6762933614441502892[26] = state[3];
   out_6762933614441502892[27] = 0;
   out_6762933614441502892[28] = 0;
   out_6762933614441502892[29] = 0;
   out_6762933614441502892[30] = 0;
   out_6762933614441502892[31] = 1;
   out_6762933614441502892[32] = 0;
   out_6762933614441502892[33] = 0;
   out_6762933614441502892[34] = 1;
   out_6762933614441502892[35] = 0;
   out_6762933614441502892[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_6762933614441502892[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_6762933614441502892[38] = 0;
   out_6762933614441502892[39] = -state[7];
   out_6762933614441502892[40] = state[6];
   out_6762933614441502892[41] = 0;
   out_6762933614441502892[42] = state[4];
   out_6762933614441502892[43] = -state[3];
   out_6762933614441502892[44] = 0;
   out_6762933614441502892[45] = 0;
   out_6762933614441502892[46] = 0;
   out_6762933614441502892[47] = 0;
   out_6762933614441502892[48] = 0;
   out_6762933614441502892[49] = 0;
   out_6762933614441502892[50] = 1;
   out_6762933614441502892[51] = 0;
   out_6762933614441502892[52] = 0;
   out_6762933614441502892[53] = 1;
}
void h_13(double *state, double *unused, double *out_7916241417105448636) {
   out_7916241417105448636[0] = state[3];
   out_7916241417105448636[1] = state[4];
   out_7916241417105448636[2] = state[5];
}
void H_13(double *state, double *unused, double *out_7727000755841222856) {
   out_7727000755841222856[0] = 0;
   out_7727000755841222856[1] = 0;
   out_7727000755841222856[2] = 0;
   out_7727000755841222856[3] = 1;
   out_7727000755841222856[4] = 0;
   out_7727000755841222856[5] = 0;
   out_7727000755841222856[6] = 0;
   out_7727000755841222856[7] = 0;
   out_7727000755841222856[8] = 0;
   out_7727000755841222856[9] = 0;
   out_7727000755841222856[10] = 0;
   out_7727000755841222856[11] = 0;
   out_7727000755841222856[12] = 0;
   out_7727000755841222856[13] = 0;
   out_7727000755841222856[14] = 0;
   out_7727000755841222856[15] = 0;
   out_7727000755841222856[16] = 0;
   out_7727000755841222856[17] = 0;
   out_7727000755841222856[18] = 0;
   out_7727000755841222856[19] = 0;
   out_7727000755841222856[20] = 0;
   out_7727000755841222856[21] = 0;
   out_7727000755841222856[22] = 1;
   out_7727000755841222856[23] = 0;
   out_7727000755841222856[24] = 0;
   out_7727000755841222856[25] = 0;
   out_7727000755841222856[26] = 0;
   out_7727000755841222856[27] = 0;
   out_7727000755841222856[28] = 0;
   out_7727000755841222856[29] = 0;
   out_7727000755841222856[30] = 0;
   out_7727000755841222856[31] = 0;
   out_7727000755841222856[32] = 0;
   out_7727000755841222856[33] = 0;
   out_7727000755841222856[34] = 0;
   out_7727000755841222856[35] = 0;
   out_7727000755841222856[36] = 0;
   out_7727000755841222856[37] = 0;
   out_7727000755841222856[38] = 0;
   out_7727000755841222856[39] = 0;
   out_7727000755841222856[40] = 0;
   out_7727000755841222856[41] = 1;
   out_7727000755841222856[42] = 0;
   out_7727000755841222856[43] = 0;
   out_7727000755841222856[44] = 0;
   out_7727000755841222856[45] = 0;
   out_7727000755841222856[46] = 0;
   out_7727000755841222856[47] = 0;
   out_7727000755841222856[48] = 0;
   out_7727000755841222856[49] = 0;
   out_7727000755841222856[50] = 0;
   out_7727000755841222856[51] = 0;
   out_7727000755841222856[52] = 0;
   out_7727000755841222856[53] = 0;
}
void h_14(double *state, double *unused, double *out_2979945660090579822) {
   out_2979945660090579822[0] = state[6];
   out_2979945660090579822[1] = state[7];
   out_2979945660090579822[2] = state[8];
}
void H_14(double *state, double *unused, double *out_6976033724834071128) {
   out_6976033724834071128[0] = 0;
   out_6976033724834071128[1] = 0;
   out_6976033724834071128[2] = 0;
   out_6976033724834071128[3] = 0;
   out_6976033724834071128[4] = 0;
   out_6976033724834071128[5] = 0;
   out_6976033724834071128[6] = 1;
   out_6976033724834071128[7] = 0;
   out_6976033724834071128[8] = 0;
   out_6976033724834071128[9] = 0;
   out_6976033724834071128[10] = 0;
   out_6976033724834071128[11] = 0;
   out_6976033724834071128[12] = 0;
   out_6976033724834071128[13] = 0;
   out_6976033724834071128[14] = 0;
   out_6976033724834071128[15] = 0;
   out_6976033724834071128[16] = 0;
   out_6976033724834071128[17] = 0;
   out_6976033724834071128[18] = 0;
   out_6976033724834071128[19] = 0;
   out_6976033724834071128[20] = 0;
   out_6976033724834071128[21] = 0;
   out_6976033724834071128[22] = 0;
   out_6976033724834071128[23] = 0;
   out_6976033724834071128[24] = 0;
   out_6976033724834071128[25] = 1;
   out_6976033724834071128[26] = 0;
   out_6976033724834071128[27] = 0;
   out_6976033724834071128[28] = 0;
   out_6976033724834071128[29] = 0;
   out_6976033724834071128[30] = 0;
   out_6976033724834071128[31] = 0;
   out_6976033724834071128[32] = 0;
   out_6976033724834071128[33] = 0;
   out_6976033724834071128[34] = 0;
   out_6976033724834071128[35] = 0;
   out_6976033724834071128[36] = 0;
   out_6976033724834071128[37] = 0;
   out_6976033724834071128[38] = 0;
   out_6976033724834071128[39] = 0;
   out_6976033724834071128[40] = 0;
   out_6976033724834071128[41] = 0;
   out_6976033724834071128[42] = 0;
   out_6976033724834071128[43] = 0;
   out_6976033724834071128[44] = 1;
   out_6976033724834071128[45] = 0;
   out_6976033724834071128[46] = 0;
   out_6976033724834071128[47] = 0;
   out_6976033724834071128[48] = 0;
   out_6976033724834071128[49] = 0;
   out_6976033724834071128[50] = 0;
   out_6976033724834071128[51] = 0;
   out_6976033724834071128[52] = 0;
   out_6976033724834071128[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_950811045176085071) {
  err_fun(nom_x, delta_x, out_950811045176085071);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_8124414794224248656) {
  inv_err_fun(nom_x, true_x, out_8124414794224248656);
}
void pose_H_mod_fun(double *state, double *out_5091192774421596936) {
  H_mod_fun(state, out_5091192774421596936);
}
void pose_f_fun(double *state, double dt, double *out_689295325467725276) {
  f_fun(state,  dt, out_689295325467725276);
}
void pose_F_fun(double *state, double dt, double *out_568098559991050065) {
  F_fun(state,  dt, out_568098559991050065);
}
void pose_h_4(double *state, double *unused, double *out_1793178502310491541) {
  h_4(state, unused, out_1793178502310491541);
}
void pose_H_4(double *state, double *unused, double *out_7507469492535995959) {
  H_4(state, unused, out_7507469492535995959);
}
void pose_h_10(double *state, double *unused, double *out_8626208071814118839) {
  h_10(state, unused, out_8626208071814118839);
}
void pose_H_10(double *state, double *unused, double *out_6762933614441502892) {
  H_10(state, unused, out_6762933614441502892);
}
void pose_h_13(double *state, double *unused, double *out_7916241417105448636) {
  h_13(state, unused, out_7916241417105448636);
}
void pose_H_13(double *state, double *unused, double *out_7727000755841222856) {
  H_13(state, unused, out_7727000755841222856);
}
void pose_h_14(double *state, double *unused, double *out_2979945660090579822) {
  h_14(state, unused, out_2979945660090579822);
}
void pose_H_14(double *state, double *unused, double *out_6976033724834071128) {
  H_14(state, unused, out_6976033724834071128);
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
