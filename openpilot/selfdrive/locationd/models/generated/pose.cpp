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
void err_fun(double *nom_x, double *delta_x, double *out_6008957500595582936) {
   out_6008957500595582936[0] = delta_x[0] + nom_x[0];
   out_6008957500595582936[1] = delta_x[1] + nom_x[1];
   out_6008957500595582936[2] = delta_x[2] + nom_x[2];
   out_6008957500595582936[3] = delta_x[3] + nom_x[3];
   out_6008957500595582936[4] = delta_x[4] + nom_x[4];
   out_6008957500595582936[5] = delta_x[5] + nom_x[5];
   out_6008957500595582936[6] = delta_x[6] + nom_x[6];
   out_6008957500595582936[7] = delta_x[7] + nom_x[7];
   out_6008957500595582936[8] = delta_x[8] + nom_x[8];
   out_6008957500595582936[9] = delta_x[9] + nom_x[9];
   out_6008957500595582936[10] = delta_x[10] + nom_x[10];
   out_6008957500595582936[11] = delta_x[11] + nom_x[11];
   out_6008957500595582936[12] = delta_x[12] + nom_x[12];
   out_6008957500595582936[13] = delta_x[13] + nom_x[13];
   out_6008957500595582936[14] = delta_x[14] + nom_x[14];
   out_6008957500595582936[15] = delta_x[15] + nom_x[15];
   out_6008957500595582936[16] = delta_x[16] + nom_x[16];
   out_6008957500595582936[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_994687947935217557) {
   out_994687947935217557[0] = -nom_x[0] + true_x[0];
   out_994687947935217557[1] = -nom_x[1] + true_x[1];
   out_994687947935217557[2] = -nom_x[2] + true_x[2];
   out_994687947935217557[3] = -nom_x[3] + true_x[3];
   out_994687947935217557[4] = -nom_x[4] + true_x[4];
   out_994687947935217557[5] = -nom_x[5] + true_x[5];
   out_994687947935217557[6] = -nom_x[6] + true_x[6];
   out_994687947935217557[7] = -nom_x[7] + true_x[7];
   out_994687947935217557[8] = -nom_x[8] + true_x[8];
   out_994687947935217557[9] = -nom_x[9] + true_x[9];
   out_994687947935217557[10] = -nom_x[10] + true_x[10];
   out_994687947935217557[11] = -nom_x[11] + true_x[11];
   out_994687947935217557[12] = -nom_x[12] + true_x[12];
   out_994687947935217557[13] = -nom_x[13] + true_x[13];
   out_994687947935217557[14] = -nom_x[14] + true_x[14];
   out_994687947935217557[15] = -nom_x[15] + true_x[15];
   out_994687947935217557[16] = -nom_x[16] + true_x[16];
   out_994687947935217557[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_4737228062803166302) {
   out_4737228062803166302[0] = 1.0;
   out_4737228062803166302[1] = 0.0;
   out_4737228062803166302[2] = 0.0;
   out_4737228062803166302[3] = 0.0;
   out_4737228062803166302[4] = 0.0;
   out_4737228062803166302[5] = 0.0;
   out_4737228062803166302[6] = 0.0;
   out_4737228062803166302[7] = 0.0;
   out_4737228062803166302[8] = 0.0;
   out_4737228062803166302[9] = 0.0;
   out_4737228062803166302[10] = 0.0;
   out_4737228062803166302[11] = 0.0;
   out_4737228062803166302[12] = 0.0;
   out_4737228062803166302[13] = 0.0;
   out_4737228062803166302[14] = 0.0;
   out_4737228062803166302[15] = 0.0;
   out_4737228062803166302[16] = 0.0;
   out_4737228062803166302[17] = 0.0;
   out_4737228062803166302[18] = 0.0;
   out_4737228062803166302[19] = 1.0;
   out_4737228062803166302[20] = 0.0;
   out_4737228062803166302[21] = 0.0;
   out_4737228062803166302[22] = 0.0;
   out_4737228062803166302[23] = 0.0;
   out_4737228062803166302[24] = 0.0;
   out_4737228062803166302[25] = 0.0;
   out_4737228062803166302[26] = 0.0;
   out_4737228062803166302[27] = 0.0;
   out_4737228062803166302[28] = 0.0;
   out_4737228062803166302[29] = 0.0;
   out_4737228062803166302[30] = 0.0;
   out_4737228062803166302[31] = 0.0;
   out_4737228062803166302[32] = 0.0;
   out_4737228062803166302[33] = 0.0;
   out_4737228062803166302[34] = 0.0;
   out_4737228062803166302[35] = 0.0;
   out_4737228062803166302[36] = 0.0;
   out_4737228062803166302[37] = 0.0;
   out_4737228062803166302[38] = 1.0;
   out_4737228062803166302[39] = 0.0;
   out_4737228062803166302[40] = 0.0;
   out_4737228062803166302[41] = 0.0;
   out_4737228062803166302[42] = 0.0;
   out_4737228062803166302[43] = 0.0;
   out_4737228062803166302[44] = 0.0;
   out_4737228062803166302[45] = 0.0;
   out_4737228062803166302[46] = 0.0;
   out_4737228062803166302[47] = 0.0;
   out_4737228062803166302[48] = 0.0;
   out_4737228062803166302[49] = 0.0;
   out_4737228062803166302[50] = 0.0;
   out_4737228062803166302[51] = 0.0;
   out_4737228062803166302[52] = 0.0;
   out_4737228062803166302[53] = 0.0;
   out_4737228062803166302[54] = 0.0;
   out_4737228062803166302[55] = 0.0;
   out_4737228062803166302[56] = 0.0;
   out_4737228062803166302[57] = 1.0;
   out_4737228062803166302[58] = 0.0;
   out_4737228062803166302[59] = 0.0;
   out_4737228062803166302[60] = 0.0;
   out_4737228062803166302[61] = 0.0;
   out_4737228062803166302[62] = 0.0;
   out_4737228062803166302[63] = 0.0;
   out_4737228062803166302[64] = 0.0;
   out_4737228062803166302[65] = 0.0;
   out_4737228062803166302[66] = 0.0;
   out_4737228062803166302[67] = 0.0;
   out_4737228062803166302[68] = 0.0;
   out_4737228062803166302[69] = 0.0;
   out_4737228062803166302[70] = 0.0;
   out_4737228062803166302[71] = 0.0;
   out_4737228062803166302[72] = 0.0;
   out_4737228062803166302[73] = 0.0;
   out_4737228062803166302[74] = 0.0;
   out_4737228062803166302[75] = 0.0;
   out_4737228062803166302[76] = 1.0;
   out_4737228062803166302[77] = 0.0;
   out_4737228062803166302[78] = 0.0;
   out_4737228062803166302[79] = 0.0;
   out_4737228062803166302[80] = 0.0;
   out_4737228062803166302[81] = 0.0;
   out_4737228062803166302[82] = 0.0;
   out_4737228062803166302[83] = 0.0;
   out_4737228062803166302[84] = 0.0;
   out_4737228062803166302[85] = 0.0;
   out_4737228062803166302[86] = 0.0;
   out_4737228062803166302[87] = 0.0;
   out_4737228062803166302[88] = 0.0;
   out_4737228062803166302[89] = 0.0;
   out_4737228062803166302[90] = 0.0;
   out_4737228062803166302[91] = 0.0;
   out_4737228062803166302[92] = 0.0;
   out_4737228062803166302[93] = 0.0;
   out_4737228062803166302[94] = 0.0;
   out_4737228062803166302[95] = 1.0;
   out_4737228062803166302[96] = 0.0;
   out_4737228062803166302[97] = 0.0;
   out_4737228062803166302[98] = 0.0;
   out_4737228062803166302[99] = 0.0;
   out_4737228062803166302[100] = 0.0;
   out_4737228062803166302[101] = 0.0;
   out_4737228062803166302[102] = 0.0;
   out_4737228062803166302[103] = 0.0;
   out_4737228062803166302[104] = 0.0;
   out_4737228062803166302[105] = 0.0;
   out_4737228062803166302[106] = 0.0;
   out_4737228062803166302[107] = 0.0;
   out_4737228062803166302[108] = 0.0;
   out_4737228062803166302[109] = 0.0;
   out_4737228062803166302[110] = 0.0;
   out_4737228062803166302[111] = 0.0;
   out_4737228062803166302[112] = 0.0;
   out_4737228062803166302[113] = 0.0;
   out_4737228062803166302[114] = 1.0;
   out_4737228062803166302[115] = 0.0;
   out_4737228062803166302[116] = 0.0;
   out_4737228062803166302[117] = 0.0;
   out_4737228062803166302[118] = 0.0;
   out_4737228062803166302[119] = 0.0;
   out_4737228062803166302[120] = 0.0;
   out_4737228062803166302[121] = 0.0;
   out_4737228062803166302[122] = 0.0;
   out_4737228062803166302[123] = 0.0;
   out_4737228062803166302[124] = 0.0;
   out_4737228062803166302[125] = 0.0;
   out_4737228062803166302[126] = 0.0;
   out_4737228062803166302[127] = 0.0;
   out_4737228062803166302[128] = 0.0;
   out_4737228062803166302[129] = 0.0;
   out_4737228062803166302[130] = 0.0;
   out_4737228062803166302[131] = 0.0;
   out_4737228062803166302[132] = 0.0;
   out_4737228062803166302[133] = 1.0;
   out_4737228062803166302[134] = 0.0;
   out_4737228062803166302[135] = 0.0;
   out_4737228062803166302[136] = 0.0;
   out_4737228062803166302[137] = 0.0;
   out_4737228062803166302[138] = 0.0;
   out_4737228062803166302[139] = 0.0;
   out_4737228062803166302[140] = 0.0;
   out_4737228062803166302[141] = 0.0;
   out_4737228062803166302[142] = 0.0;
   out_4737228062803166302[143] = 0.0;
   out_4737228062803166302[144] = 0.0;
   out_4737228062803166302[145] = 0.0;
   out_4737228062803166302[146] = 0.0;
   out_4737228062803166302[147] = 0.0;
   out_4737228062803166302[148] = 0.0;
   out_4737228062803166302[149] = 0.0;
   out_4737228062803166302[150] = 0.0;
   out_4737228062803166302[151] = 0.0;
   out_4737228062803166302[152] = 1.0;
   out_4737228062803166302[153] = 0.0;
   out_4737228062803166302[154] = 0.0;
   out_4737228062803166302[155] = 0.0;
   out_4737228062803166302[156] = 0.0;
   out_4737228062803166302[157] = 0.0;
   out_4737228062803166302[158] = 0.0;
   out_4737228062803166302[159] = 0.0;
   out_4737228062803166302[160] = 0.0;
   out_4737228062803166302[161] = 0.0;
   out_4737228062803166302[162] = 0.0;
   out_4737228062803166302[163] = 0.0;
   out_4737228062803166302[164] = 0.0;
   out_4737228062803166302[165] = 0.0;
   out_4737228062803166302[166] = 0.0;
   out_4737228062803166302[167] = 0.0;
   out_4737228062803166302[168] = 0.0;
   out_4737228062803166302[169] = 0.0;
   out_4737228062803166302[170] = 0.0;
   out_4737228062803166302[171] = 1.0;
   out_4737228062803166302[172] = 0.0;
   out_4737228062803166302[173] = 0.0;
   out_4737228062803166302[174] = 0.0;
   out_4737228062803166302[175] = 0.0;
   out_4737228062803166302[176] = 0.0;
   out_4737228062803166302[177] = 0.0;
   out_4737228062803166302[178] = 0.0;
   out_4737228062803166302[179] = 0.0;
   out_4737228062803166302[180] = 0.0;
   out_4737228062803166302[181] = 0.0;
   out_4737228062803166302[182] = 0.0;
   out_4737228062803166302[183] = 0.0;
   out_4737228062803166302[184] = 0.0;
   out_4737228062803166302[185] = 0.0;
   out_4737228062803166302[186] = 0.0;
   out_4737228062803166302[187] = 0.0;
   out_4737228062803166302[188] = 0.0;
   out_4737228062803166302[189] = 0.0;
   out_4737228062803166302[190] = 1.0;
   out_4737228062803166302[191] = 0.0;
   out_4737228062803166302[192] = 0.0;
   out_4737228062803166302[193] = 0.0;
   out_4737228062803166302[194] = 0.0;
   out_4737228062803166302[195] = 0.0;
   out_4737228062803166302[196] = 0.0;
   out_4737228062803166302[197] = 0.0;
   out_4737228062803166302[198] = 0.0;
   out_4737228062803166302[199] = 0.0;
   out_4737228062803166302[200] = 0.0;
   out_4737228062803166302[201] = 0.0;
   out_4737228062803166302[202] = 0.0;
   out_4737228062803166302[203] = 0.0;
   out_4737228062803166302[204] = 0.0;
   out_4737228062803166302[205] = 0.0;
   out_4737228062803166302[206] = 0.0;
   out_4737228062803166302[207] = 0.0;
   out_4737228062803166302[208] = 0.0;
   out_4737228062803166302[209] = 1.0;
   out_4737228062803166302[210] = 0.0;
   out_4737228062803166302[211] = 0.0;
   out_4737228062803166302[212] = 0.0;
   out_4737228062803166302[213] = 0.0;
   out_4737228062803166302[214] = 0.0;
   out_4737228062803166302[215] = 0.0;
   out_4737228062803166302[216] = 0.0;
   out_4737228062803166302[217] = 0.0;
   out_4737228062803166302[218] = 0.0;
   out_4737228062803166302[219] = 0.0;
   out_4737228062803166302[220] = 0.0;
   out_4737228062803166302[221] = 0.0;
   out_4737228062803166302[222] = 0.0;
   out_4737228062803166302[223] = 0.0;
   out_4737228062803166302[224] = 0.0;
   out_4737228062803166302[225] = 0.0;
   out_4737228062803166302[226] = 0.0;
   out_4737228062803166302[227] = 0.0;
   out_4737228062803166302[228] = 1.0;
   out_4737228062803166302[229] = 0.0;
   out_4737228062803166302[230] = 0.0;
   out_4737228062803166302[231] = 0.0;
   out_4737228062803166302[232] = 0.0;
   out_4737228062803166302[233] = 0.0;
   out_4737228062803166302[234] = 0.0;
   out_4737228062803166302[235] = 0.0;
   out_4737228062803166302[236] = 0.0;
   out_4737228062803166302[237] = 0.0;
   out_4737228062803166302[238] = 0.0;
   out_4737228062803166302[239] = 0.0;
   out_4737228062803166302[240] = 0.0;
   out_4737228062803166302[241] = 0.0;
   out_4737228062803166302[242] = 0.0;
   out_4737228062803166302[243] = 0.0;
   out_4737228062803166302[244] = 0.0;
   out_4737228062803166302[245] = 0.0;
   out_4737228062803166302[246] = 0.0;
   out_4737228062803166302[247] = 1.0;
   out_4737228062803166302[248] = 0.0;
   out_4737228062803166302[249] = 0.0;
   out_4737228062803166302[250] = 0.0;
   out_4737228062803166302[251] = 0.0;
   out_4737228062803166302[252] = 0.0;
   out_4737228062803166302[253] = 0.0;
   out_4737228062803166302[254] = 0.0;
   out_4737228062803166302[255] = 0.0;
   out_4737228062803166302[256] = 0.0;
   out_4737228062803166302[257] = 0.0;
   out_4737228062803166302[258] = 0.0;
   out_4737228062803166302[259] = 0.0;
   out_4737228062803166302[260] = 0.0;
   out_4737228062803166302[261] = 0.0;
   out_4737228062803166302[262] = 0.0;
   out_4737228062803166302[263] = 0.0;
   out_4737228062803166302[264] = 0.0;
   out_4737228062803166302[265] = 0.0;
   out_4737228062803166302[266] = 1.0;
   out_4737228062803166302[267] = 0.0;
   out_4737228062803166302[268] = 0.0;
   out_4737228062803166302[269] = 0.0;
   out_4737228062803166302[270] = 0.0;
   out_4737228062803166302[271] = 0.0;
   out_4737228062803166302[272] = 0.0;
   out_4737228062803166302[273] = 0.0;
   out_4737228062803166302[274] = 0.0;
   out_4737228062803166302[275] = 0.0;
   out_4737228062803166302[276] = 0.0;
   out_4737228062803166302[277] = 0.0;
   out_4737228062803166302[278] = 0.0;
   out_4737228062803166302[279] = 0.0;
   out_4737228062803166302[280] = 0.0;
   out_4737228062803166302[281] = 0.0;
   out_4737228062803166302[282] = 0.0;
   out_4737228062803166302[283] = 0.0;
   out_4737228062803166302[284] = 0.0;
   out_4737228062803166302[285] = 1.0;
   out_4737228062803166302[286] = 0.0;
   out_4737228062803166302[287] = 0.0;
   out_4737228062803166302[288] = 0.0;
   out_4737228062803166302[289] = 0.0;
   out_4737228062803166302[290] = 0.0;
   out_4737228062803166302[291] = 0.0;
   out_4737228062803166302[292] = 0.0;
   out_4737228062803166302[293] = 0.0;
   out_4737228062803166302[294] = 0.0;
   out_4737228062803166302[295] = 0.0;
   out_4737228062803166302[296] = 0.0;
   out_4737228062803166302[297] = 0.0;
   out_4737228062803166302[298] = 0.0;
   out_4737228062803166302[299] = 0.0;
   out_4737228062803166302[300] = 0.0;
   out_4737228062803166302[301] = 0.0;
   out_4737228062803166302[302] = 0.0;
   out_4737228062803166302[303] = 0.0;
   out_4737228062803166302[304] = 1.0;
   out_4737228062803166302[305] = 0.0;
   out_4737228062803166302[306] = 0.0;
   out_4737228062803166302[307] = 0.0;
   out_4737228062803166302[308] = 0.0;
   out_4737228062803166302[309] = 0.0;
   out_4737228062803166302[310] = 0.0;
   out_4737228062803166302[311] = 0.0;
   out_4737228062803166302[312] = 0.0;
   out_4737228062803166302[313] = 0.0;
   out_4737228062803166302[314] = 0.0;
   out_4737228062803166302[315] = 0.0;
   out_4737228062803166302[316] = 0.0;
   out_4737228062803166302[317] = 0.0;
   out_4737228062803166302[318] = 0.0;
   out_4737228062803166302[319] = 0.0;
   out_4737228062803166302[320] = 0.0;
   out_4737228062803166302[321] = 0.0;
   out_4737228062803166302[322] = 0.0;
   out_4737228062803166302[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_3771096755902561288) {
   out_3771096755902561288[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_3771096755902561288[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_3771096755902561288[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_3771096755902561288[3] = dt*state[12] + state[3];
   out_3771096755902561288[4] = dt*state[13] + state[4];
   out_3771096755902561288[5] = dt*state[14] + state[5];
   out_3771096755902561288[6] = state[6];
   out_3771096755902561288[7] = state[7];
   out_3771096755902561288[8] = state[8];
   out_3771096755902561288[9] = state[9];
   out_3771096755902561288[10] = state[10];
   out_3771096755902561288[11] = state[11];
   out_3771096755902561288[12] = state[12];
   out_3771096755902561288[13] = state[13];
   out_3771096755902561288[14] = state[14];
   out_3771096755902561288[15] = state[15];
   out_3771096755902561288[16] = state[16];
   out_3771096755902561288[17] = state[17];
}
void F_fun(double *state, double dt, double *out_6103855768401763583) {
   out_6103855768401763583[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6103855768401763583[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6103855768401763583[2] = 0;
   out_6103855768401763583[3] = 0;
   out_6103855768401763583[4] = 0;
   out_6103855768401763583[5] = 0;
   out_6103855768401763583[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6103855768401763583[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6103855768401763583[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6103855768401763583[9] = 0;
   out_6103855768401763583[10] = 0;
   out_6103855768401763583[11] = 0;
   out_6103855768401763583[12] = 0;
   out_6103855768401763583[13] = 0;
   out_6103855768401763583[14] = 0;
   out_6103855768401763583[15] = 0;
   out_6103855768401763583[16] = 0;
   out_6103855768401763583[17] = 0;
   out_6103855768401763583[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6103855768401763583[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6103855768401763583[20] = 0;
   out_6103855768401763583[21] = 0;
   out_6103855768401763583[22] = 0;
   out_6103855768401763583[23] = 0;
   out_6103855768401763583[24] = 0;
   out_6103855768401763583[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6103855768401763583[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6103855768401763583[27] = 0;
   out_6103855768401763583[28] = 0;
   out_6103855768401763583[29] = 0;
   out_6103855768401763583[30] = 0;
   out_6103855768401763583[31] = 0;
   out_6103855768401763583[32] = 0;
   out_6103855768401763583[33] = 0;
   out_6103855768401763583[34] = 0;
   out_6103855768401763583[35] = 0;
   out_6103855768401763583[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6103855768401763583[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6103855768401763583[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6103855768401763583[39] = 0;
   out_6103855768401763583[40] = 0;
   out_6103855768401763583[41] = 0;
   out_6103855768401763583[42] = 0;
   out_6103855768401763583[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6103855768401763583[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6103855768401763583[45] = 0;
   out_6103855768401763583[46] = 0;
   out_6103855768401763583[47] = 0;
   out_6103855768401763583[48] = 0;
   out_6103855768401763583[49] = 0;
   out_6103855768401763583[50] = 0;
   out_6103855768401763583[51] = 0;
   out_6103855768401763583[52] = 0;
   out_6103855768401763583[53] = 0;
   out_6103855768401763583[54] = 0;
   out_6103855768401763583[55] = 0;
   out_6103855768401763583[56] = 0;
   out_6103855768401763583[57] = 1;
   out_6103855768401763583[58] = 0;
   out_6103855768401763583[59] = 0;
   out_6103855768401763583[60] = 0;
   out_6103855768401763583[61] = 0;
   out_6103855768401763583[62] = 0;
   out_6103855768401763583[63] = 0;
   out_6103855768401763583[64] = 0;
   out_6103855768401763583[65] = 0;
   out_6103855768401763583[66] = dt;
   out_6103855768401763583[67] = 0;
   out_6103855768401763583[68] = 0;
   out_6103855768401763583[69] = 0;
   out_6103855768401763583[70] = 0;
   out_6103855768401763583[71] = 0;
   out_6103855768401763583[72] = 0;
   out_6103855768401763583[73] = 0;
   out_6103855768401763583[74] = 0;
   out_6103855768401763583[75] = 0;
   out_6103855768401763583[76] = 1;
   out_6103855768401763583[77] = 0;
   out_6103855768401763583[78] = 0;
   out_6103855768401763583[79] = 0;
   out_6103855768401763583[80] = 0;
   out_6103855768401763583[81] = 0;
   out_6103855768401763583[82] = 0;
   out_6103855768401763583[83] = 0;
   out_6103855768401763583[84] = 0;
   out_6103855768401763583[85] = dt;
   out_6103855768401763583[86] = 0;
   out_6103855768401763583[87] = 0;
   out_6103855768401763583[88] = 0;
   out_6103855768401763583[89] = 0;
   out_6103855768401763583[90] = 0;
   out_6103855768401763583[91] = 0;
   out_6103855768401763583[92] = 0;
   out_6103855768401763583[93] = 0;
   out_6103855768401763583[94] = 0;
   out_6103855768401763583[95] = 1;
   out_6103855768401763583[96] = 0;
   out_6103855768401763583[97] = 0;
   out_6103855768401763583[98] = 0;
   out_6103855768401763583[99] = 0;
   out_6103855768401763583[100] = 0;
   out_6103855768401763583[101] = 0;
   out_6103855768401763583[102] = 0;
   out_6103855768401763583[103] = 0;
   out_6103855768401763583[104] = dt;
   out_6103855768401763583[105] = 0;
   out_6103855768401763583[106] = 0;
   out_6103855768401763583[107] = 0;
   out_6103855768401763583[108] = 0;
   out_6103855768401763583[109] = 0;
   out_6103855768401763583[110] = 0;
   out_6103855768401763583[111] = 0;
   out_6103855768401763583[112] = 0;
   out_6103855768401763583[113] = 0;
   out_6103855768401763583[114] = 1;
   out_6103855768401763583[115] = 0;
   out_6103855768401763583[116] = 0;
   out_6103855768401763583[117] = 0;
   out_6103855768401763583[118] = 0;
   out_6103855768401763583[119] = 0;
   out_6103855768401763583[120] = 0;
   out_6103855768401763583[121] = 0;
   out_6103855768401763583[122] = 0;
   out_6103855768401763583[123] = 0;
   out_6103855768401763583[124] = 0;
   out_6103855768401763583[125] = 0;
   out_6103855768401763583[126] = 0;
   out_6103855768401763583[127] = 0;
   out_6103855768401763583[128] = 0;
   out_6103855768401763583[129] = 0;
   out_6103855768401763583[130] = 0;
   out_6103855768401763583[131] = 0;
   out_6103855768401763583[132] = 0;
   out_6103855768401763583[133] = 1;
   out_6103855768401763583[134] = 0;
   out_6103855768401763583[135] = 0;
   out_6103855768401763583[136] = 0;
   out_6103855768401763583[137] = 0;
   out_6103855768401763583[138] = 0;
   out_6103855768401763583[139] = 0;
   out_6103855768401763583[140] = 0;
   out_6103855768401763583[141] = 0;
   out_6103855768401763583[142] = 0;
   out_6103855768401763583[143] = 0;
   out_6103855768401763583[144] = 0;
   out_6103855768401763583[145] = 0;
   out_6103855768401763583[146] = 0;
   out_6103855768401763583[147] = 0;
   out_6103855768401763583[148] = 0;
   out_6103855768401763583[149] = 0;
   out_6103855768401763583[150] = 0;
   out_6103855768401763583[151] = 0;
   out_6103855768401763583[152] = 1;
   out_6103855768401763583[153] = 0;
   out_6103855768401763583[154] = 0;
   out_6103855768401763583[155] = 0;
   out_6103855768401763583[156] = 0;
   out_6103855768401763583[157] = 0;
   out_6103855768401763583[158] = 0;
   out_6103855768401763583[159] = 0;
   out_6103855768401763583[160] = 0;
   out_6103855768401763583[161] = 0;
   out_6103855768401763583[162] = 0;
   out_6103855768401763583[163] = 0;
   out_6103855768401763583[164] = 0;
   out_6103855768401763583[165] = 0;
   out_6103855768401763583[166] = 0;
   out_6103855768401763583[167] = 0;
   out_6103855768401763583[168] = 0;
   out_6103855768401763583[169] = 0;
   out_6103855768401763583[170] = 0;
   out_6103855768401763583[171] = 1;
   out_6103855768401763583[172] = 0;
   out_6103855768401763583[173] = 0;
   out_6103855768401763583[174] = 0;
   out_6103855768401763583[175] = 0;
   out_6103855768401763583[176] = 0;
   out_6103855768401763583[177] = 0;
   out_6103855768401763583[178] = 0;
   out_6103855768401763583[179] = 0;
   out_6103855768401763583[180] = 0;
   out_6103855768401763583[181] = 0;
   out_6103855768401763583[182] = 0;
   out_6103855768401763583[183] = 0;
   out_6103855768401763583[184] = 0;
   out_6103855768401763583[185] = 0;
   out_6103855768401763583[186] = 0;
   out_6103855768401763583[187] = 0;
   out_6103855768401763583[188] = 0;
   out_6103855768401763583[189] = 0;
   out_6103855768401763583[190] = 1;
   out_6103855768401763583[191] = 0;
   out_6103855768401763583[192] = 0;
   out_6103855768401763583[193] = 0;
   out_6103855768401763583[194] = 0;
   out_6103855768401763583[195] = 0;
   out_6103855768401763583[196] = 0;
   out_6103855768401763583[197] = 0;
   out_6103855768401763583[198] = 0;
   out_6103855768401763583[199] = 0;
   out_6103855768401763583[200] = 0;
   out_6103855768401763583[201] = 0;
   out_6103855768401763583[202] = 0;
   out_6103855768401763583[203] = 0;
   out_6103855768401763583[204] = 0;
   out_6103855768401763583[205] = 0;
   out_6103855768401763583[206] = 0;
   out_6103855768401763583[207] = 0;
   out_6103855768401763583[208] = 0;
   out_6103855768401763583[209] = 1;
   out_6103855768401763583[210] = 0;
   out_6103855768401763583[211] = 0;
   out_6103855768401763583[212] = 0;
   out_6103855768401763583[213] = 0;
   out_6103855768401763583[214] = 0;
   out_6103855768401763583[215] = 0;
   out_6103855768401763583[216] = 0;
   out_6103855768401763583[217] = 0;
   out_6103855768401763583[218] = 0;
   out_6103855768401763583[219] = 0;
   out_6103855768401763583[220] = 0;
   out_6103855768401763583[221] = 0;
   out_6103855768401763583[222] = 0;
   out_6103855768401763583[223] = 0;
   out_6103855768401763583[224] = 0;
   out_6103855768401763583[225] = 0;
   out_6103855768401763583[226] = 0;
   out_6103855768401763583[227] = 0;
   out_6103855768401763583[228] = 1;
   out_6103855768401763583[229] = 0;
   out_6103855768401763583[230] = 0;
   out_6103855768401763583[231] = 0;
   out_6103855768401763583[232] = 0;
   out_6103855768401763583[233] = 0;
   out_6103855768401763583[234] = 0;
   out_6103855768401763583[235] = 0;
   out_6103855768401763583[236] = 0;
   out_6103855768401763583[237] = 0;
   out_6103855768401763583[238] = 0;
   out_6103855768401763583[239] = 0;
   out_6103855768401763583[240] = 0;
   out_6103855768401763583[241] = 0;
   out_6103855768401763583[242] = 0;
   out_6103855768401763583[243] = 0;
   out_6103855768401763583[244] = 0;
   out_6103855768401763583[245] = 0;
   out_6103855768401763583[246] = 0;
   out_6103855768401763583[247] = 1;
   out_6103855768401763583[248] = 0;
   out_6103855768401763583[249] = 0;
   out_6103855768401763583[250] = 0;
   out_6103855768401763583[251] = 0;
   out_6103855768401763583[252] = 0;
   out_6103855768401763583[253] = 0;
   out_6103855768401763583[254] = 0;
   out_6103855768401763583[255] = 0;
   out_6103855768401763583[256] = 0;
   out_6103855768401763583[257] = 0;
   out_6103855768401763583[258] = 0;
   out_6103855768401763583[259] = 0;
   out_6103855768401763583[260] = 0;
   out_6103855768401763583[261] = 0;
   out_6103855768401763583[262] = 0;
   out_6103855768401763583[263] = 0;
   out_6103855768401763583[264] = 0;
   out_6103855768401763583[265] = 0;
   out_6103855768401763583[266] = 1;
   out_6103855768401763583[267] = 0;
   out_6103855768401763583[268] = 0;
   out_6103855768401763583[269] = 0;
   out_6103855768401763583[270] = 0;
   out_6103855768401763583[271] = 0;
   out_6103855768401763583[272] = 0;
   out_6103855768401763583[273] = 0;
   out_6103855768401763583[274] = 0;
   out_6103855768401763583[275] = 0;
   out_6103855768401763583[276] = 0;
   out_6103855768401763583[277] = 0;
   out_6103855768401763583[278] = 0;
   out_6103855768401763583[279] = 0;
   out_6103855768401763583[280] = 0;
   out_6103855768401763583[281] = 0;
   out_6103855768401763583[282] = 0;
   out_6103855768401763583[283] = 0;
   out_6103855768401763583[284] = 0;
   out_6103855768401763583[285] = 1;
   out_6103855768401763583[286] = 0;
   out_6103855768401763583[287] = 0;
   out_6103855768401763583[288] = 0;
   out_6103855768401763583[289] = 0;
   out_6103855768401763583[290] = 0;
   out_6103855768401763583[291] = 0;
   out_6103855768401763583[292] = 0;
   out_6103855768401763583[293] = 0;
   out_6103855768401763583[294] = 0;
   out_6103855768401763583[295] = 0;
   out_6103855768401763583[296] = 0;
   out_6103855768401763583[297] = 0;
   out_6103855768401763583[298] = 0;
   out_6103855768401763583[299] = 0;
   out_6103855768401763583[300] = 0;
   out_6103855768401763583[301] = 0;
   out_6103855768401763583[302] = 0;
   out_6103855768401763583[303] = 0;
   out_6103855768401763583[304] = 1;
   out_6103855768401763583[305] = 0;
   out_6103855768401763583[306] = 0;
   out_6103855768401763583[307] = 0;
   out_6103855768401763583[308] = 0;
   out_6103855768401763583[309] = 0;
   out_6103855768401763583[310] = 0;
   out_6103855768401763583[311] = 0;
   out_6103855768401763583[312] = 0;
   out_6103855768401763583[313] = 0;
   out_6103855768401763583[314] = 0;
   out_6103855768401763583[315] = 0;
   out_6103855768401763583[316] = 0;
   out_6103855768401763583[317] = 0;
   out_6103855768401763583[318] = 0;
   out_6103855768401763583[319] = 0;
   out_6103855768401763583[320] = 0;
   out_6103855768401763583[321] = 0;
   out_6103855768401763583[322] = 0;
   out_6103855768401763583[323] = 1;
}
void h_4(double *state, double *unused, double *out_4366579912402594294) {
   out_4366579912402594294[0] = state[6] + state[9];
   out_4366579912402594294[1] = state[7] + state[10];
   out_4366579912402594294[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_8556997625867304579) {
   out_8556997625867304579[0] = 0;
   out_8556997625867304579[1] = 0;
   out_8556997625867304579[2] = 0;
   out_8556997625867304579[3] = 0;
   out_8556997625867304579[4] = 0;
   out_8556997625867304579[5] = 0;
   out_8556997625867304579[6] = 1;
   out_8556997625867304579[7] = 0;
   out_8556997625867304579[8] = 0;
   out_8556997625867304579[9] = 1;
   out_8556997625867304579[10] = 0;
   out_8556997625867304579[11] = 0;
   out_8556997625867304579[12] = 0;
   out_8556997625867304579[13] = 0;
   out_8556997625867304579[14] = 0;
   out_8556997625867304579[15] = 0;
   out_8556997625867304579[16] = 0;
   out_8556997625867304579[17] = 0;
   out_8556997625867304579[18] = 0;
   out_8556997625867304579[19] = 0;
   out_8556997625867304579[20] = 0;
   out_8556997625867304579[21] = 0;
   out_8556997625867304579[22] = 0;
   out_8556997625867304579[23] = 0;
   out_8556997625867304579[24] = 0;
   out_8556997625867304579[25] = 1;
   out_8556997625867304579[26] = 0;
   out_8556997625867304579[27] = 0;
   out_8556997625867304579[28] = 1;
   out_8556997625867304579[29] = 0;
   out_8556997625867304579[30] = 0;
   out_8556997625867304579[31] = 0;
   out_8556997625867304579[32] = 0;
   out_8556997625867304579[33] = 0;
   out_8556997625867304579[34] = 0;
   out_8556997625867304579[35] = 0;
   out_8556997625867304579[36] = 0;
   out_8556997625867304579[37] = 0;
   out_8556997625867304579[38] = 0;
   out_8556997625867304579[39] = 0;
   out_8556997625867304579[40] = 0;
   out_8556997625867304579[41] = 0;
   out_8556997625867304579[42] = 0;
   out_8556997625867304579[43] = 0;
   out_8556997625867304579[44] = 1;
   out_8556997625867304579[45] = 0;
   out_8556997625867304579[46] = 0;
   out_8556997625867304579[47] = 1;
   out_8556997625867304579[48] = 0;
   out_8556997625867304579[49] = 0;
   out_8556997625867304579[50] = 0;
   out_8556997625867304579[51] = 0;
   out_8556997625867304579[52] = 0;
   out_8556997625867304579[53] = 0;
}
void h_10(double *state, double *unused, double *out_8285853672239035672) {
   out_8285853672239035672[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_8285853672239035672[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_8285853672239035672[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_4363831724920250698) {
   out_4363831724920250698[0] = 0;
   out_4363831724920250698[1] = 9.8100000000000005*cos(state[1]);
   out_4363831724920250698[2] = 0;
   out_4363831724920250698[3] = 0;
   out_4363831724920250698[4] = -state[8];
   out_4363831724920250698[5] = state[7];
   out_4363831724920250698[6] = 0;
   out_4363831724920250698[7] = state[5];
   out_4363831724920250698[8] = -state[4];
   out_4363831724920250698[9] = 0;
   out_4363831724920250698[10] = 0;
   out_4363831724920250698[11] = 0;
   out_4363831724920250698[12] = 1;
   out_4363831724920250698[13] = 0;
   out_4363831724920250698[14] = 0;
   out_4363831724920250698[15] = 1;
   out_4363831724920250698[16] = 0;
   out_4363831724920250698[17] = 0;
   out_4363831724920250698[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_4363831724920250698[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_4363831724920250698[20] = 0;
   out_4363831724920250698[21] = state[8];
   out_4363831724920250698[22] = 0;
   out_4363831724920250698[23] = -state[6];
   out_4363831724920250698[24] = -state[5];
   out_4363831724920250698[25] = 0;
   out_4363831724920250698[26] = state[3];
   out_4363831724920250698[27] = 0;
   out_4363831724920250698[28] = 0;
   out_4363831724920250698[29] = 0;
   out_4363831724920250698[30] = 0;
   out_4363831724920250698[31] = 1;
   out_4363831724920250698[32] = 0;
   out_4363831724920250698[33] = 0;
   out_4363831724920250698[34] = 1;
   out_4363831724920250698[35] = 0;
   out_4363831724920250698[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_4363831724920250698[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_4363831724920250698[38] = 0;
   out_4363831724920250698[39] = -state[7];
   out_4363831724920250698[40] = state[6];
   out_4363831724920250698[41] = 0;
   out_4363831724920250698[42] = state[4];
   out_4363831724920250698[43] = -state[3];
   out_4363831724920250698[44] = 0;
   out_4363831724920250698[45] = 0;
   out_4363831724920250698[46] = 0;
   out_4363831724920250698[47] = 0;
   out_4363831724920250698[48] = 0;
   out_4363831724920250698[49] = 0;
   out_4363831724920250698[50] = 1;
   out_4363831724920250698[51] = 0;
   out_4363831724920250698[52] = 0;
   out_4363831724920250698[53] = 1;
}
void h_13(double *state, double *unused, double *out_1227232720009792573) {
   out_1227232720009792573[0] = state[3];
   out_1227232720009792573[1] = state[4];
   out_1227232720009792573[2] = state[5];
}
void H_13(double *state, double *unused, double *out_5344723800534971778) {
   out_5344723800534971778[0] = 0;
   out_5344723800534971778[1] = 0;
   out_5344723800534971778[2] = 0;
   out_5344723800534971778[3] = 1;
   out_5344723800534971778[4] = 0;
   out_5344723800534971778[5] = 0;
   out_5344723800534971778[6] = 0;
   out_5344723800534971778[7] = 0;
   out_5344723800534971778[8] = 0;
   out_5344723800534971778[9] = 0;
   out_5344723800534971778[10] = 0;
   out_5344723800534971778[11] = 0;
   out_5344723800534971778[12] = 0;
   out_5344723800534971778[13] = 0;
   out_5344723800534971778[14] = 0;
   out_5344723800534971778[15] = 0;
   out_5344723800534971778[16] = 0;
   out_5344723800534971778[17] = 0;
   out_5344723800534971778[18] = 0;
   out_5344723800534971778[19] = 0;
   out_5344723800534971778[20] = 0;
   out_5344723800534971778[21] = 0;
   out_5344723800534971778[22] = 1;
   out_5344723800534971778[23] = 0;
   out_5344723800534971778[24] = 0;
   out_5344723800534971778[25] = 0;
   out_5344723800534971778[26] = 0;
   out_5344723800534971778[27] = 0;
   out_5344723800534971778[28] = 0;
   out_5344723800534971778[29] = 0;
   out_5344723800534971778[30] = 0;
   out_5344723800534971778[31] = 0;
   out_5344723800534971778[32] = 0;
   out_5344723800534971778[33] = 0;
   out_5344723800534971778[34] = 0;
   out_5344723800534971778[35] = 0;
   out_5344723800534971778[36] = 0;
   out_5344723800534971778[37] = 0;
   out_5344723800534971778[38] = 0;
   out_5344723800534971778[39] = 0;
   out_5344723800534971778[40] = 0;
   out_5344723800534971778[41] = 1;
   out_5344723800534971778[42] = 0;
   out_5344723800534971778[43] = 0;
   out_5344723800534971778[44] = 0;
   out_5344723800534971778[45] = 0;
   out_5344723800534971778[46] = 0;
   out_5344723800534971778[47] = 0;
   out_5344723800534971778[48] = 0;
   out_5344723800534971778[49] = 0;
   out_5344723800534971778[50] = 0;
   out_5344723800534971778[51] = 0;
   out_5344723800534971778[52] = 0;
   out_5344723800534971778[53] = 0;
}
void h_14(double *state, double *unused, double *out_2076837648421934210) {
   out_2076837648421934210[0] = state[6];
   out_2076837648421934210[1] = state[7];
   out_2076837648421934210[2] = state[8];
}
void H_14(double *state, double *unused, double *out_4593756769527820050) {
   out_4593756769527820050[0] = 0;
   out_4593756769527820050[1] = 0;
   out_4593756769527820050[2] = 0;
   out_4593756769527820050[3] = 0;
   out_4593756769527820050[4] = 0;
   out_4593756769527820050[5] = 0;
   out_4593756769527820050[6] = 1;
   out_4593756769527820050[7] = 0;
   out_4593756769527820050[8] = 0;
   out_4593756769527820050[9] = 0;
   out_4593756769527820050[10] = 0;
   out_4593756769527820050[11] = 0;
   out_4593756769527820050[12] = 0;
   out_4593756769527820050[13] = 0;
   out_4593756769527820050[14] = 0;
   out_4593756769527820050[15] = 0;
   out_4593756769527820050[16] = 0;
   out_4593756769527820050[17] = 0;
   out_4593756769527820050[18] = 0;
   out_4593756769527820050[19] = 0;
   out_4593756769527820050[20] = 0;
   out_4593756769527820050[21] = 0;
   out_4593756769527820050[22] = 0;
   out_4593756769527820050[23] = 0;
   out_4593756769527820050[24] = 0;
   out_4593756769527820050[25] = 1;
   out_4593756769527820050[26] = 0;
   out_4593756769527820050[27] = 0;
   out_4593756769527820050[28] = 0;
   out_4593756769527820050[29] = 0;
   out_4593756769527820050[30] = 0;
   out_4593756769527820050[31] = 0;
   out_4593756769527820050[32] = 0;
   out_4593756769527820050[33] = 0;
   out_4593756769527820050[34] = 0;
   out_4593756769527820050[35] = 0;
   out_4593756769527820050[36] = 0;
   out_4593756769527820050[37] = 0;
   out_4593756769527820050[38] = 0;
   out_4593756769527820050[39] = 0;
   out_4593756769527820050[40] = 0;
   out_4593756769527820050[41] = 0;
   out_4593756769527820050[42] = 0;
   out_4593756769527820050[43] = 0;
   out_4593756769527820050[44] = 1;
   out_4593756769527820050[45] = 0;
   out_4593756769527820050[46] = 0;
   out_4593756769527820050[47] = 0;
   out_4593756769527820050[48] = 0;
   out_4593756769527820050[49] = 0;
   out_4593756769527820050[50] = 0;
   out_4593756769527820050[51] = 0;
   out_4593756769527820050[52] = 0;
   out_4593756769527820050[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_6008957500595582936) {
  err_fun(nom_x, delta_x, out_6008957500595582936);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_994687947935217557) {
  inv_err_fun(nom_x, true_x, out_994687947935217557);
}
void pose_H_mod_fun(double *state, double *out_4737228062803166302) {
  H_mod_fun(state, out_4737228062803166302);
}
void pose_f_fun(double *state, double dt, double *out_3771096755902561288) {
  f_fun(state,  dt, out_3771096755902561288);
}
void pose_F_fun(double *state, double dt, double *out_6103855768401763583) {
  F_fun(state,  dt, out_6103855768401763583);
}
void pose_h_4(double *state, double *unused, double *out_4366579912402594294) {
  h_4(state, unused, out_4366579912402594294);
}
void pose_H_4(double *state, double *unused, double *out_8556997625867304579) {
  H_4(state, unused, out_8556997625867304579);
}
void pose_h_10(double *state, double *unused, double *out_8285853672239035672) {
  h_10(state, unused, out_8285853672239035672);
}
void pose_H_10(double *state, double *unused, double *out_4363831724920250698) {
  H_10(state, unused, out_4363831724920250698);
}
void pose_h_13(double *state, double *unused, double *out_1227232720009792573) {
  h_13(state, unused, out_1227232720009792573);
}
void pose_H_13(double *state, double *unused, double *out_5344723800534971778) {
  H_13(state, unused, out_5344723800534971778);
}
void pose_h_14(double *state, double *unused, double *out_2076837648421934210) {
  h_14(state, unused, out_2076837648421934210);
}
void pose_H_14(double *state, double *unused, double *out_4593756769527820050) {
  H_14(state, unused, out_4593756769527820050);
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
