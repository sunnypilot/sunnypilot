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
void err_fun(double *nom_x, double *delta_x, double *out_8168416739606895803) {
   out_8168416739606895803[0] = delta_x[0] + nom_x[0];
   out_8168416739606895803[1] = delta_x[1] + nom_x[1];
   out_8168416739606895803[2] = delta_x[2] + nom_x[2];
   out_8168416739606895803[3] = delta_x[3] + nom_x[3];
   out_8168416739606895803[4] = delta_x[4] + nom_x[4];
   out_8168416739606895803[5] = delta_x[5] + nom_x[5];
   out_8168416739606895803[6] = delta_x[6] + nom_x[6];
   out_8168416739606895803[7] = delta_x[7] + nom_x[7];
   out_8168416739606895803[8] = delta_x[8] + nom_x[8];
   out_8168416739606895803[9] = delta_x[9] + nom_x[9];
   out_8168416739606895803[10] = delta_x[10] + nom_x[10];
   out_8168416739606895803[11] = delta_x[11] + nom_x[11];
   out_8168416739606895803[12] = delta_x[12] + nom_x[12];
   out_8168416739606895803[13] = delta_x[13] + nom_x[13];
   out_8168416739606895803[14] = delta_x[14] + nom_x[14];
   out_8168416739606895803[15] = delta_x[15] + nom_x[15];
   out_8168416739606895803[16] = delta_x[16] + nom_x[16];
   out_8168416739606895803[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_3057897882863967962) {
   out_3057897882863967962[0] = -nom_x[0] + true_x[0];
   out_3057897882863967962[1] = -nom_x[1] + true_x[1];
   out_3057897882863967962[2] = -nom_x[2] + true_x[2];
   out_3057897882863967962[3] = -nom_x[3] + true_x[3];
   out_3057897882863967962[4] = -nom_x[4] + true_x[4];
   out_3057897882863967962[5] = -nom_x[5] + true_x[5];
   out_3057897882863967962[6] = -nom_x[6] + true_x[6];
   out_3057897882863967962[7] = -nom_x[7] + true_x[7];
   out_3057897882863967962[8] = -nom_x[8] + true_x[8];
   out_3057897882863967962[9] = -nom_x[9] + true_x[9];
   out_3057897882863967962[10] = -nom_x[10] + true_x[10];
   out_3057897882863967962[11] = -nom_x[11] + true_x[11];
   out_3057897882863967962[12] = -nom_x[12] + true_x[12];
   out_3057897882863967962[13] = -nom_x[13] + true_x[13];
   out_3057897882863967962[14] = -nom_x[14] + true_x[14];
   out_3057897882863967962[15] = -nom_x[15] + true_x[15];
   out_3057897882863967962[16] = -nom_x[16] + true_x[16];
   out_3057897882863967962[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_6594382606130563608) {
   out_6594382606130563608[0] = 1.0;
   out_6594382606130563608[1] = 0.0;
   out_6594382606130563608[2] = 0.0;
   out_6594382606130563608[3] = 0.0;
   out_6594382606130563608[4] = 0.0;
   out_6594382606130563608[5] = 0.0;
   out_6594382606130563608[6] = 0.0;
   out_6594382606130563608[7] = 0.0;
   out_6594382606130563608[8] = 0.0;
   out_6594382606130563608[9] = 0.0;
   out_6594382606130563608[10] = 0.0;
   out_6594382606130563608[11] = 0.0;
   out_6594382606130563608[12] = 0.0;
   out_6594382606130563608[13] = 0.0;
   out_6594382606130563608[14] = 0.0;
   out_6594382606130563608[15] = 0.0;
   out_6594382606130563608[16] = 0.0;
   out_6594382606130563608[17] = 0.0;
   out_6594382606130563608[18] = 0.0;
   out_6594382606130563608[19] = 1.0;
   out_6594382606130563608[20] = 0.0;
   out_6594382606130563608[21] = 0.0;
   out_6594382606130563608[22] = 0.0;
   out_6594382606130563608[23] = 0.0;
   out_6594382606130563608[24] = 0.0;
   out_6594382606130563608[25] = 0.0;
   out_6594382606130563608[26] = 0.0;
   out_6594382606130563608[27] = 0.0;
   out_6594382606130563608[28] = 0.0;
   out_6594382606130563608[29] = 0.0;
   out_6594382606130563608[30] = 0.0;
   out_6594382606130563608[31] = 0.0;
   out_6594382606130563608[32] = 0.0;
   out_6594382606130563608[33] = 0.0;
   out_6594382606130563608[34] = 0.0;
   out_6594382606130563608[35] = 0.0;
   out_6594382606130563608[36] = 0.0;
   out_6594382606130563608[37] = 0.0;
   out_6594382606130563608[38] = 1.0;
   out_6594382606130563608[39] = 0.0;
   out_6594382606130563608[40] = 0.0;
   out_6594382606130563608[41] = 0.0;
   out_6594382606130563608[42] = 0.0;
   out_6594382606130563608[43] = 0.0;
   out_6594382606130563608[44] = 0.0;
   out_6594382606130563608[45] = 0.0;
   out_6594382606130563608[46] = 0.0;
   out_6594382606130563608[47] = 0.0;
   out_6594382606130563608[48] = 0.0;
   out_6594382606130563608[49] = 0.0;
   out_6594382606130563608[50] = 0.0;
   out_6594382606130563608[51] = 0.0;
   out_6594382606130563608[52] = 0.0;
   out_6594382606130563608[53] = 0.0;
   out_6594382606130563608[54] = 0.0;
   out_6594382606130563608[55] = 0.0;
   out_6594382606130563608[56] = 0.0;
   out_6594382606130563608[57] = 1.0;
   out_6594382606130563608[58] = 0.0;
   out_6594382606130563608[59] = 0.0;
   out_6594382606130563608[60] = 0.0;
   out_6594382606130563608[61] = 0.0;
   out_6594382606130563608[62] = 0.0;
   out_6594382606130563608[63] = 0.0;
   out_6594382606130563608[64] = 0.0;
   out_6594382606130563608[65] = 0.0;
   out_6594382606130563608[66] = 0.0;
   out_6594382606130563608[67] = 0.0;
   out_6594382606130563608[68] = 0.0;
   out_6594382606130563608[69] = 0.0;
   out_6594382606130563608[70] = 0.0;
   out_6594382606130563608[71] = 0.0;
   out_6594382606130563608[72] = 0.0;
   out_6594382606130563608[73] = 0.0;
   out_6594382606130563608[74] = 0.0;
   out_6594382606130563608[75] = 0.0;
   out_6594382606130563608[76] = 1.0;
   out_6594382606130563608[77] = 0.0;
   out_6594382606130563608[78] = 0.0;
   out_6594382606130563608[79] = 0.0;
   out_6594382606130563608[80] = 0.0;
   out_6594382606130563608[81] = 0.0;
   out_6594382606130563608[82] = 0.0;
   out_6594382606130563608[83] = 0.0;
   out_6594382606130563608[84] = 0.0;
   out_6594382606130563608[85] = 0.0;
   out_6594382606130563608[86] = 0.0;
   out_6594382606130563608[87] = 0.0;
   out_6594382606130563608[88] = 0.0;
   out_6594382606130563608[89] = 0.0;
   out_6594382606130563608[90] = 0.0;
   out_6594382606130563608[91] = 0.0;
   out_6594382606130563608[92] = 0.0;
   out_6594382606130563608[93] = 0.0;
   out_6594382606130563608[94] = 0.0;
   out_6594382606130563608[95] = 1.0;
   out_6594382606130563608[96] = 0.0;
   out_6594382606130563608[97] = 0.0;
   out_6594382606130563608[98] = 0.0;
   out_6594382606130563608[99] = 0.0;
   out_6594382606130563608[100] = 0.0;
   out_6594382606130563608[101] = 0.0;
   out_6594382606130563608[102] = 0.0;
   out_6594382606130563608[103] = 0.0;
   out_6594382606130563608[104] = 0.0;
   out_6594382606130563608[105] = 0.0;
   out_6594382606130563608[106] = 0.0;
   out_6594382606130563608[107] = 0.0;
   out_6594382606130563608[108] = 0.0;
   out_6594382606130563608[109] = 0.0;
   out_6594382606130563608[110] = 0.0;
   out_6594382606130563608[111] = 0.0;
   out_6594382606130563608[112] = 0.0;
   out_6594382606130563608[113] = 0.0;
   out_6594382606130563608[114] = 1.0;
   out_6594382606130563608[115] = 0.0;
   out_6594382606130563608[116] = 0.0;
   out_6594382606130563608[117] = 0.0;
   out_6594382606130563608[118] = 0.0;
   out_6594382606130563608[119] = 0.0;
   out_6594382606130563608[120] = 0.0;
   out_6594382606130563608[121] = 0.0;
   out_6594382606130563608[122] = 0.0;
   out_6594382606130563608[123] = 0.0;
   out_6594382606130563608[124] = 0.0;
   out_6594382606130563608[125] = 0.0;
   out_6594382606130563608[126] = 0.0;
   out_6594382606130563608[127] = 0.0;
   out_6594382606130563608[128] = 0.0;
   out_6594382606130563608[129] = 0.0;
   out_6594382606130563608[130] = 0.0;
   out_6594382606130563608[131] = 0.0;
   out_6594382606130563608[132] = 0.0;
   out_6594382606130563608[133] = 1.0;
   out_6594382606130563608[134] = 0.0;
   out_6594382606130563608[135] = 0.0;
   out_6594382606130563608[136] = 0.0;
   out_6594382606130563608[137] = 0.0;
   out_6594382606130563608[138] = 0.0;
   out_6594382606130563608[139] = 0.0;
   out_6594382606130563608[140] = 0.0;
   out_6594382606130563608[141] = 0.0;
   out_6594382606130563608[142] = 0.0;
   out_6594382606130563608[143] = 0.0;
   out_6594382606130563608[144] = 0.0;
   out_6594382606130563608[145] = 0.0;
   out_6594382606130563608[146] = 0.0;
   out_6594382606130563608[147] = 0.0;
   out_6594382606130563608[148] = 0.0;
   out_6594382606130563608[149] = 0.0;
   out_6594382606130563608[150] = 0.0;
   out_6594382606130563608[151] = 0.0;
   out_6594382606130563608[152] = 1.0;
   out_6594382606130563608[153] = 0.0;
   out_6594382606130563608[154] = 0.0;
   out_6594382606130563608[155] = 0.0;
   out_6594382606130563608[156] = 0.0;
   out_6594382606130563608[157] = 0.0;
   out_6594382606130563608[158] = 0.0;
   out_6594382606130563608[159] = 0.0;
   out_6594382606130563608[160] = 0.0;
   out_6594382606130563608[161] = 0.0;
   out_6594382606130563608[162] = 0.0;
   out_6594382606130563608[163] = 0.0;
   out_6594382606130563608[164] = 0.0;
   out_6594382606130563608[165] = 0.0;
   out_6594382606130563608[166] = 0.0;
   out_6594382606130563608[167] = 0.0;
   out_6594382606130563608[168] = 0.0;
   out_6594382606130563608[169] = 0.0;
   out_6594382606130563608[170] = 0.0;
   out_6594382606130563608[171] = 1.0;
   out_6594382606130563608[172] = 0.0;
   out_6594382606130563608[173] = 0.0;
   out_6594382606130563608[174] = 0.0;
   out_6594382606130563608[175] = 0.0;
   out_6594382606130563608[176] = 0.0;
   out_6594382606130563608[177] = 0.0;
   out_6594382606130563608[178] = 0.0;
   out_6594382606130563608[179] = 0.0;
   out_6594382606130563608[180] = 0.0;
   out_6594382606130563608[181] = 0.0;
   out_6594382606130563608[182] = 0.0;
   out_6594382606130563608[183] = 0.0;
   out_6594382606130563608[184] = 0.0;
   out_6594382606130563608[185] = 0.0;
   out_6594382606130563608[186] = 0.0;
   out_6594382606130563608[187] = 0.0;
   out_6594382606130563608[188] = 0.0;
   out_6594382606130563608[189] = 0.0;
   out_6594382606130563608[190] = 1.0;
   out_6594382606130563608[191] = 0.0;
   out_6594382606130563608[192] = 0.0;
   out_6594382606130563608[193] = 0.0;
   out_6594382606130563608[194] = 0.0;
   out_6594382606130563608[195] = 0.0;
   out_6594382606130563608[196] = 0.0;
   out_6594382606130563608[197] = 0.0;
   out_6594382606130563608[198] = 0.0;
   out_6594382606130563608[199] = 0.0;
   out_6594382606130563608[200] = 0.0;
   out_6594382606130563608[201] = 0.0;
   out_6594382606130563608[202] = 0.0;
   out_6594382606130563608[203] = 0.0;
   out_6594382606130563608[204] = 0.0;
   out_6594382606130563608[205] = 0.0;
   out_6594382606130563608[206] = 0.0;
   out_6594382606130563608[207] = 0.0;
   out_6594382606130563608[208] = 0.0;
   out_6594382606130563608[209] = 1.0;
   out_6594382606130563608[210] = 0.0;
   out_6594382606130563608[211] = 0.0;
   out_6594382606130563608[212] = 0.0;
   out_6594382606130563608[213] = 0.0;
   out_6594382606130563608[214] = 0.0;
   out_6594382606130563608[215] = 0.0;
   out_6594382606130563608[216] = 0.0;
   out_6594382606130563608[217] = 0.0;
   out_6594382606130563608[218] = 0.0;
   out_6594382606130563608[219] = 0.0;
   out_6594382606130563608[220] = 0.0;
   out_6594382606130563608[221] = 0.0;
   out_6594382606130563608[222] = 0.0;
   out_6594382606130563608[223] = 0.0;
   out_6594382606130563608[224] = 0.0;
   out_6594382606130563608[225] = 0.0;
   out_6594382606130563608[226] = 0.0;
   out_6594382606130563608[227] = 0.0;
   out_6594382606130563608[228] = 1.0;
   out_6594382606130563608[229] = 0.0;
   out_6594382606130563608[230] = 0.0;
   out_6594382606130563608[231] = 0.0;
   out_6594382606130563608[232] = 0.0;
   out_6594382606130563608[233] = 0.0;
   out_6594382606130563608[234] = 0.0;
   out_6594382606130563608[235] = 0.0;
   out_6594382606130563608[236] = 0.0;
   out_6594382606130563608[237] = 0.0;
   out_6594382606130563608[238] = 0.0;
   out_6594382606130563608[239] = 0.0;
   out_6594382606130563608[240] = 0.0;
   out_6594382606130563608[241] = 0.0;
   out_6594382606130563608[242] = 0.0;
   out_6594382606130563608[243] = 0.0;
   out_6594382606130563608[244] = 0.0;
   out_6594382606130563608[245] = 0.0;
   out_6594382606130563608[246] = 0.0;
   out_6594382606130563608[247] = 1.0;
   out_6594382606130563608[248] = 0.0;
   out_6594382606130563608[249] = 0.0;
   out_6594382606130563608[250] = 0.0;
   out_6594382606130563608[251] = 0.0;
   out_6594382606130563608[252] = 0.0;
   out_6594382606130563608[253] = 0.0;
   out_6594382606130563608[254] = 0.0;
   out_6594382606130563608[255] = 0.0;
   out_6594382606130563608[256] = 0.0;
   out_6594382606130563608[257] = 0.0;
   out_6594382606130563608[258] = 0.0;
   out_6594382606130563608[259] = 0.0;
   out_6594382606130563608[260] = 0.0;
   out_6594382606130563608[261] = 0.0;
   out_6594382606130563608[262] = 0.0;
   out_6594382606130563608[263] = 0.0;
   out_6594382606130563608[264] = 0.0;
   out_6594382606130563608[265] = 0.0;
   out_6594382606130563608[266] = 1.0;
   out_6594382606130563608[267] = 0.0;
   out_6594382606130563608[268] = 0.0;
   out_6594382606130563608[269] = 0.0;
   out_6594382606130563608[270] = 0.0;
   out_6594382606130563608[271] = 0.0;
   out_6594382606130563608[272] = 0.0;
   out_6594382606130563608[273] = 0.0;
   out_6594382606130563608[274] = 0.0;
   out_6594382606130563608[275] = 0.0;
   out_6594382606130563608[276] = 0.0;
   out_6594382606130563608[277] = 0.0;
   out_6594382606130563608[278] = 0.0;
   out_6594382606130563608[279] = 0.0;
   out_6594382606130563608[280] = 0.0;
   out_6594382606130563608[281] = 0.0;
   out_6594382606130563608[282] = 0.0;
   out_6594382606130563608[283] = 0.0;
   out_6594382606130563608[284] = 0.0;
   out_6594382606130563608[285] = 1.0;
   out_6594382606130563608[286] = 0.0;
   out_6594382606130563608[287] = 0.0;
   out_6594382606130563608[288] = 0.0;
   out_6594382606130563608[289] = 0.0;
   out_6594382606130563608[290] = 0.0;
   out_6594382606130563608[291] = 0.0;
   out_6594382606130563608[292] = 0.0;
   out_6594382606130563608[293] = 0.0;
   out_6594382606130563608[294] = 0.0;
   out_6594382606130563608[295] = 0.0;
   out_6594382606130563608[296] = 0.0;
   out_6594382606130563608[297] = 0.0;
   out_6594382606130563608[298] = 0.0;
   out_6594382606130563608[299] = 0.0;
   out_6594382606130563608[300] = 0.0;
   out_6594382606130563608[301] = 0.0;
   out_6594382606130563608[302] = 0.0;
   out_6594382606130563608[303] = 0.0;
   out_6594382606130563608[304] = 1.0;
   out_6594382606130563608[305] = 0.0;
   out_6594382606130563608[306] = 0.0;
   out_6594382606130563608[307] = 0.0;
   out_6594382606130563608[308] = 0.0;
   out_6594382606130563608[309] = 0.0;
   out_6594382606130563608[310] = 0.0;
   out_6594382606130563608[311] = 0.0;
   out_6594382606130563608[312] = 0.0;
   out_6594382606130563608[313] = 0.0;
   out_6594382606130563608[314] = 0.0;
   out_6594382606130563608[315] = 0.0;
   out_6594382606130563608[316] = 0.0;
   out_6594382606130563608[317] = 0.0;
   out_6594382606130563608[318] = 0.0;
   out_6594382606130563608[319] = 0.0;
   out_6594382606130563608[320] = 0.0;
   out_6594382606130563608[321] = 0.0;
   out_6594382606130563608[322] = 0.0;
   out_6594382606130563608[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_6504340226095737101) {
   out_6504340226095737101[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_6504340226095737101[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_6504340226095737101[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_6504340226095737101[3] = dt*state[12] + state[3];
   out_6504340226095737101[4] = dt*state[13] + state[4];
   out_6504340226095737101[5] = dt*state[14] + state[5];
   out_6504340226095737101[6] = state[6];
   out_6504340226095737101[7] = state[7];
   out_6504340226095737101[8] = state[8];
   out_6504340226095737101[9] = state[9];
   out_6504340226095737101[10] = state[10];
   out_6504340226095737101[11] = state[11];
   out_6504340226095737101[12] = state[12];
   out_6504340226095737101[13] = state[13];
   out_6504340226095737101[14] = state[14];
   out_6504340226095737101[15] = state[15];
   out_6504340226095737101[16] = state[16];
   out_6504340226095737101[17] = state[17];
}
void F_fun(double *state, double dt, double *out_4607914382712738234) {
   out_4607914382712738234[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4607914382712738234[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4607914382712738234[2] = 0;
   out_4607914382712738234[3] = 0;
   out_4607914382712738234[4] = 0;
   out_4607914382712738234[5] = 0;
   out_4607914382712738234[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4607914382712738234[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4607914382712738234[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4607914382712738234[9] = 0;
   out_4607914382712738234[10] = 0;
   out_4607914382712738234[11] = 0;
   out_4607914382712738234[12] = 0;
   out_4607914382712738234[13] = 0;
   out_4607914382712738234[14] = 0;
   out_4607914382712738234[15] = 0;
   out_4607914382712738234[16] = 0;
   out_4607914382712738234[17] = 0;
   out_4607914382712738234[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4607914382712738234[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4607914382712738234[20] = 0;
   out_4607914382712738234[21] = 0;
   out_4607914382712738234[22] = 0;
   out_4607914382712738234[23] = 0;
   out_4607914382712738234[24] = 0;
   out_4607914382712738234[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4607914382712738234[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4607914382712738234[27] = 0;
   out_4607914382712738234[28] = 0;
   out_4607914382712738234[29] = 0;
   out_4607914382712738234[30] = 0;
   out_4607914382712738234[31] = 0;
   out_4607914382712738234[32] = 0;
   out_4607914382712738234[33] = 0;
   out_4607914382712738234[34] = 0;
   out_4607914382712738234[35] = 0;
   out_4607914382712738234[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4607914382712738234[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4607914382712738234[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4607914382712738234[39] = 0;
   out_4607914382712738234[40] = 0;
   out_4607914382712738234[41] = 0;
   out_4607914382712738234[42] = 0;
   out_4607914382712738234[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4607914382712738234[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4607914382712738234[45] = 0;
   out_4607914382712738234[46] = 0;
   out_4607914382712738234[47] = 0;
   out_4607914382712738234[48] = 0;
   out_4607914382712738234[49] = 0;
   out_4607914382712738234[50] = 0;
   out_4607914382712738234[51] = 0;
   out_4607914382712738234[52] = 0;
   out_4607914382712738234[53] = 0;
   out_4607914382712738234[54] = 0;
   out_4607914382712738234[55] = 0;
   out_4607914382712738234[56] = 0;
   out_4607914382712738234[57] = 1;
   out_4607914382712738234[58] = 0;
   out_4607914382712738234[59] = 0;
   out_4607914382712738234[60] = 0;
   out_4607914382712738234[61] = 0;
   out_4607914382712738234[62] = 0;
   out_4607914382712738234[63] = 0;
   out_4607914382712738234[64] = 0;
   out_4607914382712738234[65] = 0;
   out_4607914382712738234[66] = dt;
   out_4607914382712738234[67] = 0;
   out_4607914382712738234[68] = 0;
   out_4607914382712738234[69] = 0;
   out_4607914382712738234[70] = 0;
   out_4607914382712738234[71] = 0;
   out_4607914382712738234[72] = 0;
   out_4607914382712738234[73] = 0;
   out_4607914382712738234[74] = 0;
   out_4607914382712738234[75] = 0;
   out_4607914382712738234[76] = 1;
   out_4607914382712738234[77] = 0;
   out_4607914382712738234[78] = 0;
   out_4607914382712738234[79] = 0;
   out_4607914382712738234[80] = 0;
   out_4607914382712738234[81] = 0;
   out_4607914382712738234[82] = 0;
   out_4607914382712738234[83] = 0;
   out_4607914382712738234[84] = 0;
   out_4607914382712738234[85] = dt;
   out_4607914382712738234[86] = 0;
   out_4607914382712738234[87] = 0;
   out_4607914382712738234[88] = 0;
   out_4607914382712738234[89] = 0;
   out_4607914382712738234[90] = 0;
   out_4607914382712738234[91] = 0;
   out_4607914382712738234[92] = 0;
   out_4607914382712738234[93] = 0;
   out_4607914382712738234[94] = 0;
   out_4607914382712738234[95] = 1;
   out_4607914382712738234[96] = 0;
   out_4607914382712738234[97] = 0;
   out_4607914382712738234[98] = 0;
   out_4607914382712738234[99] = 0;
   out_4607914382712738234[100] = 0;
   out_4607914382712738234[101] = 0;
   out_4607914382712738234[102] = 0;
   out_4607914382712738234[103] = 0;
   out_4607914382712738234[104] = dt;
   out_4607914382712738234[105] = 0;
   out_4607914382712738234[106] = 0;
   out_4607914382712738234[107] = 0;
   out_4607914382712738234[108] = 0;
   out_4607914382712738234[109] = 0;
   out_4607914382712738234[110] = 0;
   out_4607914382712738234[111] = 0;
   out_4607914382712738234[112] = 0;
   out_4607914382712738234[113] = 0;
   out_4607914382712738234[114] = 1;
   out_4607914382712738234[115] = 0;
   out_4607914382712738234[116] = 0;
   out_4607914382712738234[117] = 0;
   out_4607914382712738234[118] = 0;
   out_4607914382712738234[119] = 0;
   out_4607914382712738234[120] = 0;
   out_4607914382712738234[121] = 0;
   out_4607914382712738234[122] = 0;
   out_4607914382712738234[123] = 0;
   out_4607914382712738234[124] = 0;
   out_4607914382712738234[125] = 0;
   out_4607914382712738234[126] = 0;
   out_4607914382712738234[127] = 0;
   out_4607914382712738234[128] = 0;
   out_4607914382712738234[129] = 0;
   out_4607914382712738234[130] = 0;
   out_4607914382712738234[131] = 0;
   out_4607914382712738234[132] = 0;
   out_4607914382712738234[133] = 1;
   out_4607914382712738234[134] = 0;
   out_4607914382712738234[135] = 0;
   out_4607914382712738234[136] = 0;
   out_4607914382712738234[137] = 0;
   out_4607914382712738234[138] = 0;
   out_4607914382712738234[139] = 0;
   out_4607914382712738234[140] = 0;
   out_4607914382712738234[141] = 0;
   out_4607914382712738234[142] = 0;
   out_4607914382712738234[143] = 0;
   out_4607914382712738234[144] = 0;
   out_4607914382712738234[145] = 0;
   out_4607914382712738234[146] = 0;
   out_4607914382712738234[147] = 0;
   out_4607914382712738234[148] = 0;
   out_4607914382712738234[149] = 0;
   out_4607914382712738234[150] = 0;
   out_4607914382712738234[151] = 0;
   out_4607914382712738234[152] = 1;
   out_4607914382712738234[153] = 0;
   out_4607914382712738234[154] = 0;
   out_4607914382712738234[155] = 0;
   out_4607914382712738234[156] = 0;
   out_4607914382712738234[157] = 0;
   out_4607914382712738234[158] = 0;
   out_4607914382712738234[159] = 0;
   out_4607914382712738234[160] = 0;
   out_4607914382712738234[161] = 0;
   out_4607914382712738234[162] = 0;
   out_4607914382712738234[163] = 0;
   out_4607914382712738234[164] = 0;
   out_4607914382712738234[165] = 0;
   out_4607914382712738234[166] = 0;
   out_4607914382712738234[167] = 0;
   out_4607914382712738234[168] = 0;
   out_4607914382712738234[169] = 0;
   out_4607914382712738234[170] = 0;
   out_4607914382712738234[171] = 1;
   out_4607914382712738234[172] = 0;
   out_4607914382712738234[173] = 0;
   out_4607914382712738234[174] = 0;
   out_4607914382712738234[175] = 0;
   out_4607914382712738234[176] = 0;
   out_4607914382712738234[177] = 0;
   out_4607914382712738234[178] = 0;
   out_4607914382712738234[179] = 0;
   out_4607914382712738234[180] = 0;
   out_4607914382712738234[181] = 0;
   out_4607914382712738234[182] = 0;
   out_4607914382712738234[183] = 0;
   out_4607914382712738234[184] = 0;
   out_4607914382712738234[185] = 0;
   out_4607914382712738234[186] = 0;
   out_4607914382712738234[187] = 0;
   out_4607914382712738234[188] = 0;
   out_4607914382712738234[189] = 0;
   out_4607914382712738234[190] = 1;
   out_4607914382712738234[191] = 0;
   out_4607914382712738234[192] = 0;
   out_4607914382712738234[193] = 0;
   out_4607914382712738234[194] = 0;
   out_4607914382712738234[195] = 0;
   out_4607914382712738234[196] = 0;
   out_4607914382712738234[197] = 0;
   out_4607914382712738234[198] = 0;
   out_4607914382712738234[199] = 0;
   out_4607914382712738234[200] = 0;
   out_4607914382712738234[201] = 0;
   out_4607914382712738234[202] = 0;
   out_4607914382712738234[203] = 0;
   out_4607914382712738234[204] = 0;
   out_4607914382712738234[205] = 0;
   out_4607914382712738234[206] = 0;
   out_4607914382712738234[207] = 0;
   out_4607914382712738234[208] = 0;
   out_4607914382712738234[209] = 1;
   out_4607914382712738234[210] = 0;
   out_4607914382712738234[211] = 0;
   out_4607914382712738234[212] = 0;
   out_4607914382712738234[213] = 0;
   out_4607914382712738234[214] = 0;
   out_4607914382712738234[215] = 0;
   out_4607914382712738234[216] = 0;
   out_4607914382712738234[217] = 0;
   out_4607914382712738234[218] = 0;
   out_4607914382712738234[219] = 0;
   out_4607914382712738234[220] = 0;
   out_4607914382712738234[221] = 0;
   out_4607914382712738234[222] = 0;
   out_4607914382712738234[223] = 0;
   out_4607914382712738234[224] = 0;
   out_4607914382712738234[225] = 0;
   out_4607914382712738234[226] = 0;
   out_4607914382712738234[227] = 0;
   out_4607914382712738234[228] = 1;
   out_4607914382712738234[229] = 0;
   out_4607914382712738234[230] = 0;
   out_4607914382712738234[231] = 0;
   out_4607914382712738234[232] = 0;
   out_4607914382712738234[233] = 0;
   out_4607914382712738234[234] = 0;
   out_4607914382712738234[235] = 0;
   out_4607914382712738234[236] = 0;
   out_4607914382712738234[237] = 0;
   out_4607914382712738234[238] = 0;
   out_4607914382712738234[239] = 0;
   out_4607914382712738234[240] = 0;
   out_4607914382712738234[241] = 0;
   out_4607914382712738234[242] = 0;
   out_4607914382712738234[243] = 0;
   out_4607914382712738234[244] = 0;
   out_4607914382712738234[245] = 0;
   out_4607914382712738234[246] = 0;
   out_4607914382712738234[247] = 1;
   out_4607914382712738234[248] = 0;
   out_4607914382712738234[249] = 0;
   out_4607914382712738234[250] = 0;
   out_4607914382712738234[251] = 0;
   out_4607914382712738234[252] = 0;
   out_4607914382712738234[253] = 0;
   out_4607914382712738234[254] = 0;
   out_4607914382712738234[255] = 0;
   out_4607914382712738234[256] = 0;
   out_4607914382712738234[257] = 0;
   out_4607914382712738234[258] = 0;
   out_4607914382712738234[259] = 0;
   out_4607914382712738234[260] = 0;
   out_4607914382712738234[261] = 0;
   out_4607914382712738234[262] = 0;
   out_4607914382712738234[263] = 0;
   out_4607914382712738234[264] = 0;
   out_4607914382712738234[265] = 0;
   out_4607914382712738234[266] = 1;
   out_4607914382712738234[267] = 0;
   out_4607914382712738234[268] = 0;
   out_4607914382712738234[269] = 0;
   out_4607914382712738234[270] = 0;
   out_4607914382712738234[271] = 0;
   out_4607914382712738234[272] = 0;
   out_4607914382712738234[273] = 0;
   out_4607914382712738234[274] = 0;
   out_4607914382712738234[275] = 0;
   out_4607914382712738234[276] = 0;
   out_4607914382712738234[277] = 0;
   out_4607914382712738234[278] = 0;
   out_4607914382712738234[279] = 0;
   out_4607914382712738234[280] = 0;
   out_4607914382712738234[281] = 0;
   out_4607914382712738234[282] = 0;
   out_4607914382712738234[283] = 0;
   out_4607914382712738234[284] = 0;
   out_4607914382712738234[285] = 1;
   out_4607914382712738234[286] = 0;
   out_4607914382712738234[287] = 0;
   out_4607914382712738234[288] = 0;
   out_4607914382712738234[289] = 0;
   out_4607914382712738234[290] = 0;
   out_4607914382712738234[291] = 0;
   out_4607914382712738234[292] = 0;
   out_4607914382712738234[293] = 0;
   out_4607914382712738234[294] = 0;
   out_4607914382712738234[295] = 0;
   out_4607914382712738234[296] = 0;
   out_4607914382712738234[297] = 0;
   out_4607914382712738234[298] = 0;
   out_4607914382712738234[299] = 0;
   out_4607914382712738234[300] = 0;
   out_4607914382712738234[301] = 0;
   out_4607914382712738234[302] = 0;
   out_4607914382712738234[303] = 0;
   out_4607914382712738234[304] = 1;
   out_4607914382712738234[305] = 0;
   out_4607914382712738234[306] = 0;
   out_4607914382712738234[307] = 0;
   out_4607914382712738234[308] = 0;
   out_4607914382712738234[309] = 0;
   out_4607914382712738234[310] = 0;
   out_4607914382712738234[311] = 0;
   out_4607914382712738234[312] = 0;
   out_4607914382712738234[313] = 0;
   out_4607914382712738234[314] = 0;
   out_4607914382712738234[315] = 0;
   out_4607914382712738234[316] = 0;
   out_4607914382712738234[317] = 0;
   out_4607914382712738234[318] = 0;
   out_4607914382712738234[319] = 0;
   out_4607914382712738234[320] = 0;
   out_4607914382712738234[321] = 0;
   out_4607914382712738234[322] = 0;
   out_4607914382712738234[323] = 1;
}
void h_4(double *state, double *unused, double *out_2137612360266360217) {
   out_2137612360266360217[0] = state[6] + state[9];
   out_2137612360266360217[1] = state[7] + state[10];
   out_2137612360266360217[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_6699843082539907273) {
   out_6699843082539907273[0] = 0;
   out_6699843082539907273[1] = 0;
   out_6699843082539907273[2] = 0;
   out_6699843082539907273[3] = 0;
   out_6699843082539907273[4] = 0;
   out_6699843082539907273[5] = 0;
   out_6699843082539907273[6] = 1;
   out_6699843082539907273[7] = 0;
   out_6699843082539907273[8] = 0;
   out_6699843082539907273[9] = 1;
   out_6699843082539907273[10] = 0;
   out_6699843082539907273[11] = 0;
   out_6699843082539907273[12] = 0;
   out_6699843082539907273[13] = 0;
   out_6699843082539907273[14] = 0;
   out_6699843082539907273[15] = 0;
   out_6699843082539907273[16] = 0;
   out_6699843082539907273[17] = 0;
   out_6699843082539907273[18] = 0;
   out_6699843082539907273[19] = 0;
   out_6699843082539907273[20] = 0;
   out_6699843082539907273[21] = 0;
   out_6699843082539907273[22] = 0;
   out_6699843082539907273[23] = 0;
   out_6699843082539907273[24] = 0;
   out_6699843082539907273[25] = 1;
   out_6699843082539907273[26] = 0;
   out_6699843082539907273[27] = 0;
   out_6699843082539907273[28] = 1;
   out_6699843082539907273[29] = 0;
   out_6699843082539907273[30] = 0;
   out_6699843082539907273[31] = 0;
   out_6699843082539907273[32] = 0;
   out_6699843082539907273[33] = 0;
   out_6699843082539907273[34] = 0;
   out_6699843082539907273[35] = 0;
   out_6699843082539907273[36] = 0;
   out_6699843082539907273[37] = 0;
   out_6699843082539907273[38] = 0;
   out_6699843082539907273[39] = 0;
   out_6699843082539907273[40] = 0;
   out_6699843082539907273[41] = 0;
   out_6699843082539907273[42] = 0;
   out_6699843082539907273[43] = 0;
   out_6699843082539907273[44] = 1;
   out_6699843082539907273[45] = 0;
   out_6699843082539907273[46] = 0;
   out_6699843082539907273[47] = 1;
   out_6699843082539907273[48] = 0;
   out_6699843082539907273[49] = 0;
   out_6699843082539907273[50] = 0;
   out_6699843082539907273[51] = 0;
   out_6699843082539907273[52] = 0;
   out_6699843082539907273[53] = 0;
}
void h_10(double *state, double *unused, double *out_7016754519570762378) {
   out_7016754519570762378[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_7016754519570762378[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_7016754519570762378[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_8316913381183877230) {
   out_8316913381183877230[0] = 0;
   out_8316913381183877230[1] = 9.8100000000000005*cos(state[1]);
   out_8316913381183877230[2] = 0;
   out_8316913381183877230[3] = 0;
   out_8316913381183877230[4] = -state[8];
   out_8316913381183877230[5] = state[7];
   out_8316913381183877230[6] = 0;
   out_8316913381183877230[7] = state[5];
   out_8316913381183877230[8] = -state[4];
   out_8316913381183877230[9] = 0;
   out_8316913381183877230[10] = 0;
   out_8316913381183877230[11] = 0;
   out_8316913381183877230[12] = 1;
   out_8316913381183877230[13] = 0;
   out_8316913381183877230[14] = 0;
   out_8316913381183877230[15] = 1;
   out_8316913381183877230[16] = 0;
   out_8316913381183877230[17] = 0;
   out_8316913381183877230[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_8316913381183877230[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_8316913381183877230[20] = 0;
   out_8316913381183877230[21] = state[8];
   out_8316913381183877230[22] = 0;
   out_8316913381183877230[23] = -state[6];
   out_8316913381183877230[24] = -state[5];
   out_8316913381183877230[25] = 0;
   out_8316913381183877230[26] = state[3];
   out_8316913381183877230[27] = 0;
   out_8316913381183877230[28] = 0;
   out_8316913381183877230[29] = 0;
   out_8316913381183877230[30] = 0;
   out_8316913381183877230[31] = 1;
   out_8316913381183877230[32] = 0;
   out_8316913381183877230[33] = 0;
   out_8316913381183877230[34] = 1;
   out_8316913381183877230[35] = 0;
   out_8316913381183877230[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_8316913381183877230[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_8316913381183877230[38] = 0;
   out_8316913381183877230[39] = -state[7];
   out_8316913381183877230[40] = state[6];
   out_8316913381183877230[41] = 0;
   out_8316913381183877230[42] = state[4];
   out_8316913381183877230[43] = -state[3];
   out_8316913381183877230[44] = 0;
   out_8316913381183877230[45] = 0;
   out_8316913381183877230[46] = 0;
   out_8316913381183877230[47] = 0;
   out_8316913381183877230[48] = 0;
   out_8316913381183877230[49] = 0;
   out_8316913381183877230[50] = 1;
   out_8316913381183877230[51] = 0;
   out_8316913381183877230[52] = 0;
   out_8316913381183877230[53] = 1;
}
void h_13(double *state, double *unused, double *out_4613864469397978140) {
   out_4613864469397978140[0] = state[3];
   out_4613864469397978140[1] = state[4];
   out_4613864469397978140[2] = state[5];
}
void H_13(double *state, double *unused, double *out_3487569257207574472) {
   out_3487569257207574472[0] = 0;
   out_3487569257207574472[1] = 0;
   out_3487569257207574472[2] = 0;
   out_3487569257207574472[3] = 1;
   out_3487569257207574472[4] = 0;
   out_3487569257207574472[5] = 0;
   out_3487569257207574472[6] = 0;
   out_3487569257207574472[7] = 0;
   out_3487569257207574472[8] = 0;
   out_3487569257207574472[9] = 0;
   out_3487569257207574472[10] = 0;
   out_3487569257207574472[11] = 0;
   out_3487569257207574472[12] = 0;
   out_3487569257207574472[13] = 0;
   out_3487569257207574472[14] = 0;
   out_3487569257207574472[15] = 0;
   out_3487569257207574472[16] = 0;
   out_3487569257207574472[17] = 0;
   out_3487569257207574472[18] = 0;
   out_3487569257207574472[19] = 0;
   out_3487569257207574472[20] = 0;
   out_3487569257207574472[21] = 0;
   out_3487569257207574472[22] = 1;
   out_3487569257207574472[23] = 0;
   out_3487569257207574472[24] = 0;
   out_3487569257207574472[25] = 0;
   out_3487569257207574472[26] = 0;
   out_3487569257207574472[27] = 0;
   out_3487569257207574472[28] = 0;
   out_3487569257207574472[29] = 0;
   out_3487569257207574472[30] = 0;
   out_3487569257207574472[31] = 0;
   out_3487569257207574472[32] = 0;
   out_3487569257207574472[33] = 0;
   out_3487569257207574472[34] = 0;
   out_3487569257207574472[35] = 0;
   out_3487569257207574472[36] = 0;
   out_3487569257207574472[37] = 0;
   out_3487569257207574472[38] = 0;
   out_3487569257207574472[39] = 0;
   out_3487569257207574472[40] = 0;
   out_3487569257207574472[41] = 1;
   out_3487569257207574472[42] = 0;
   out_3487569257207574472[43] = 0;
   out_3487569257207574472[44] = 0;
   out_3487569257207574472[45] = 0;
   out_3487569257207574472[46] = 0;
   out_3487569257207574472[47] = 0;
   out_3487569257207574472[48] = 0;
   out_3487569257207574472[49] = 0;
   out_3487569257207574472[50] = 0;
   out_3487569257207574472[51] = 0;
   out_3487569257207574472[52] = 0;
   out_3487569257207574472[53] = 0;
}
void h_14(double *state, double *unused, double *out_760770090126629913) {
   out_760770090126629913[0] = state[6];
   out_760770090126629913[1] = state[7];
   out_760770090126629913[2] = state[8];
}
void H_14(double *state, double *unused, double *out_2736602226200422744) {
   out_2736602226200422744[0] = 0;
   out_2736602226200422744[1] = 0;
   out_2736602226200422744[2] = 0;
   out_2736602226200422744[3] = 0;
   out_2736602226200422744[4] = 0;
   out_2736602226200422744[5] = 0;
   out_2736602226200422744[6] = 1;
   out_2736602226200422744[7] = 0;
   out_2736602226200422744[8] = 0;
   out_2736602226200422744[9] = 0;
   out_2736602226200422744[10] = 0;
   out_2736602226200422744[11] = 0;
   out_2736602226200422744[12] = 0;
   out_2736602226200422744[13] = 0;
   out_2736602226200422744[14] = 0;
   out_2736602226200422744[15] = 0;
   out_2736602226200422744[16] = 0;
   out_2736602226200422744[17] = 0;
   out_2736602226200422744[18] = 0;
   out_2736602226200422744[19] = 0;
   out_2736602226200422744[20] = 0;
   out_2736602226200422744[21] = 0;
   out_2736602226200422744[22] = 0;
   out_2736602226200422744[23] = 0;
   out_2736602226200422744[24] = 0;
   out_2736602226200422744[25] = 1;
   out_2736602226200422744[26] = 0;
   out_2736602226200422744[27] = 0;
   out_2736602226200422744[28] = 0;
   out_2736602226200422744[29] = 0;
   out_2736602226200422744[30] = 0;
   out_2736602226200422744[31] = 0;
   out_2736602226200422744[32] = 0;
   out_2736602226200422744[33] = 0;
   out_2736602226200422744[34] = 0;
   out_2736602226200422744[35] = 0;
   out_2736602226200422744[36] = 0;
   out_2736602226200422744[37] = 0;
   out_2736602226200422744[38] = 0;
   out_2736602226200422744[39] = 0;
   out_2736602226200422744[40] = 0;
   out_2736602226200422744[41] = 0;
   out_2736602226200422744[42] = 0;
   out_2736602226200422744[43] = 0;
   out_2736602226200422744[44] = 1;
   out_2736602226200422744[45] = 0;
   out_2736602226200422744[46] = 0;
   out_2736602226200422744[47] = 0;
   out_2736602226200422744[48] = 0;
   out_2736602226200422744[49] = 0;
   out_2736602226200422744[50] = 0;
   out_2736602226200422744[51] = 0;
   out_2736602226200422744[52] = 0;
   out_2736602226200422744[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_8168416739606895803) {
  err_fun(nom_x, delta_x, out_8168416739606895803);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_3057897882863967962) {
  inv_err_fun(nom_x, true_x, out_3057897882863967962);
}
void pose_H_mod_fun(double *state, double *out_6594382606130563608) {
  H_mod_fun(state, out_6594382606130563608);
}
void pose_f_fun(double *state, double dt, double *out_6504340226095737101) {
  f_fun(state,  dt, out_6504340226095737101);
}
void pose_F_fun(double *state, double dt, double *out_4607914382712738234) {
  F_fun(state,  dt, out_4607914382712738234);
}
void pose_h_4(double *state, double *unused, double *out_2137612360266360217) {
  h_4(state, unused, out_2137612360266360217);
}
void pose_H_4(double *state, double *unused, double *out_6699843082539907273) {
  H_4(state, unused, out_6699843082539907273);
}
void pose_h_10(double *state, double *unused, double *out_7016754519570762378) {
  h_10(state, unused, out_7016754519570762378);
}
void pose_H_10(double *state, double *unused, double *out_8316913381183877230) {
  H_10(state, unused, out_8316913381183877230);
}
void pose_h_13(double *state, double *unused, double *out_4613864469397978140) {
  h_13(state, unused, out_4613864469397978140);
}
void pose_H_13(double *state, double *unused, double *out_3487569257207574472) {
  H_13(state, unused, out_3487569257207574472);
}
void pose_h_14(double *state, double *unused, double *out_760770090126629913) {
  h_14(state, unused, out_760770090126629913);
}
void pose_H_14(double *state, double *unused, double *out_2736602226200422744) {
  H_14(state, unused, out_2736602226200422744);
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
