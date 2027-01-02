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
void err_fun(double *nom_x, double *delta_x, double *out_1413992366957130493) {
   out_1413992366957130493[0] = delta_x[0] + nom_x[0];
   out_1413992366957130493[1] = delta_x[1] + nom_x[1];
   out_1413992366957130493[2] = delta_x[2] + nom_x[2];
   out_1413992366957130493[3] = delta_x[3] + nom_x[3];
   out_1413992366957130493[4] = delta_x[4] + nom_x[4];
   out_1413992366957130493[5] = delta_x[5] + nom_x[5];
   out_1413992366957130493[6] = delta_x[6] + nom_x[6];
   out_1413992366957130493[7] = delta_x[7] + nom_x[7];
   out_1413992366957130493[8] = delta_x[8] + nom_x[8];
   out_1413992366957130493[9] = delta_x[9] + nom_x[9];
   out_1413992366957130493[10] = delta_x[10] + nom_x[10];
   out_1413992366957130493[11] = delta_x[11] + nom_x[11];
   out_1413992366957130493[12] = delta_x[12] + nom_x[12];
   out_1413992366957130493[13] = delta_x[13] + nom_x[13];
   out_1413992366957130493[14] = delta_x[14] + nom_x[14];
   out_1413992366957130493[15] = delta_x[15] + nom_x[15];
   out_1413992366957130493[16] = delta_x[16] + nom_x[16];
   out_1413992366957130493[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_6021798224057677839) {
   out_6021798224057677839[0] = -nom_x[0] + true_x[0];
   out_6021798224057677839[1] = -nom_x[1] + true_x[1];
   out_6021798224057677839[2] = -nom_x[2] + true_x[2];
   out_6021798224057677839[3] = -nom_x[3] + true_x[3];
   out_6021798224057677839[4] = -nom_x[4] + true_x[4];
   out_6021798224057677839[5] = -nom_x[5] + true_x[5];
   out_6021798224057677839[6] = -nom_x[6] + true_x[6];
   out_6021798224057677839[7] = -nom_x[7] + true_x[7];
   out_6021798224057677839[8] = -nom_x[8] + true_x[8];
   out_6021798224057677839[9] = -nom_x[9] + true_x[9];
   out_6021798224057677839[10] = -nom_x[10] + true_x[10];
   out_6021798224057677839[11] = -nom_x[11] + true_x[11];
   out_6021798224057677839[12] = -nom_x[12] + true_x[12];
   out_6021798224057677839[13] = -nom_x[13] + true_x[13];
   out_6021798224057677839[14] = -nom_x[14] + true_x[14];
   out_6021798224057677839[15] = -nom_x[15] + true_x[15];
   out_6021798224057677839[16] = -nom_x[16] + true_x[16];
   out_6021798224057677839[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_8722251082353876409) {
   out_8722251082353876409[0] = 1.0;
   out_8722251082353876409[1] = 0.0;
   out_8722251082353876409[2] = 0.0;
   out_8722251082353876409[3] = 0.0;
   out_8722251082353876409[4] = 0.0;
   out_8722251082353876409[5] = 0.0;
   out_8722251082353876409[6] = 0.0;
   out_8722251082353876409[7] = 0.0;
   out_8722251082353876409[8] = 0.0;
   out_8722251082353876409[9] = 0.0;
   out_8722251082353876409[10] = 0.0;
   out_8722251082353876409[11] = 0.0;
   out_8722251082353876409[12] = 0.0;
   out_8722251082353876409[13] = 0.0;
   out_8722251082353876409[14] = 0.0;
   out_8722251082353876409[15] = 0.0;
   out_8722251082353876409[16] = 0.0;
   out_8722251082353876409[17] = 0.0;
   out_8722251082353876409[18] = 0.0;
   out_8722251082353876409[19] = 1.0;
   out_8722251082353876409[20] = 0.0;
   out_8722251082353876409[21] = 0.0;
   out_8722251082353876409[22] = 0.0;
   out_8722251082353876409[23] = 0.0;
   out_8722251082353876409[24] = 0.0;
   out_8722251082353876409[25] = 0.0;
   out_8722251082353876409[26] = 0.0;
   out_8722251082353876409[27] = 0.0;
   out_8722251082353876409[28] = 0.0;
   out_8722251082353876409[29] = 0.0;
   out_8722251082353876409[30] = 0.0;
   out_8722251082353876409[31] = 0.0;
   out_8722251082353876409[32] = 0.0;
   out_8722251082353876409[33] = 0.0;
   out_8722251082353876409[34] = 0.0;
   out_8722251082353876409[35] = 0.0;
   out_8722251082353876409[36] = 0.0;
   out_8722251082353876409[37] = 0.0;
   out_8722251082353876409[38] = 1.0;
   out_8722251082353876409[39] = 0.0;
   out_8722251082353876409[40] = 0.0;
   out_8722251082353876409[41] = 0.0;
   out_8722251082353876409[42] = 0.0;
   out_8722251082353876409[43] = 0.0;
   out_8722251082353876409[44] = 0.0;
   out_8722251082353876409[45] = 0.0;
   out_8722251082353876409[46] = 0.0;
   out_8722251082353876409[47] = 0.0;
   out_8722251082353876409[48] = 0.0;
   out_8722251082353876409[49] = 0.0;
   out_8722251082353876409[50] = 0.0;
   out_8722251082353876409[51] = 0.0;
   out_8722251082353876409[52] = 0.0;
   out_8722251082353876409[53] = 0.0;
   out_8722251082353876409[54] = 0.0;
   out_8722251082353876409[55] = 0.0;
   out_8722251082353876409[56] = 0.0;
   out_8722251082353876409[57] = 1.0;
   out_8722251082353876409[58] = 0.0;
   out_8722251082353876409[59] = 0.0;
   out_8722251082353876409[60] = 0.0;
   out_8722251082353876409[61] = 0.0;
   out_8722251082353876409[62] = 0.0;
   out_8722251082353876409[63] = 0.0;
   out_8722251082353876409[64] = 0.0;
   out_8722251082353876409[65] = 0.0;
   out_8722251082353876409[66] = 0.0;
   out_8722251082353876409[67] = 0.0;
   out_8722251082353876409[68] = 0.0;
   out_8722251082353876409[69] = 0.0;
   out_8722251082353876409[70] = 0.0;
   out_8722251082353876409[71] = 0.0;
   out_8722251082353876409[72] = 0.0;
   out_8722251082353876409[73] = 0.0;
   out_8722251082353876409[74] = 0.0;
   out_8722251082353876409[75] = 0.0;
   out_8722251082353876409[76] = 1.0;
   out_8722251082353876409[77] = 0.0;
   out_8722251082353876409[78] = 0.0;
   out_8722251082353876409[79] = 0.0;
   out_8722251082353876409[80] = 0.0;
   out_8722251082353876409[81] = 0.0;
   out_8722251082353876409[82] = 0.0;
   out_8722251082353876409[83] = 0.0;
   out_8722251082353876409[84] = 0.0;
   out_8722251082353876409[85] = 0.0;
   out_8722251082353876409[86] = 0.0;
   out_8722251082353876409[87] = 0.0;
   out_8722251082353876409[88] = 0.0;
   out_8722251082353876409[89] = 0.0;
   out_8722251082353876409[90] = 0.0;
   out_8722251082353876409[91] = 0.0;
   out_8722251082353876409[92] = 0.0;
   out_8722251082353876409[93] = 0.0;
   out_8722251082353876409[94] = 0.0;
   out_8722251082353876409[95] = 1.0;
   out_8722251082353876409[96] = 0.0;
   out_8722251082353876409[97] = 0.0;
   out_8722251082353876409[98] = 0.0;
   out_8722251082353876409[99] = 0.0;
   out_8722251082353876409[100] = 0.0;
   out_8722251082353876409[101] = 0.0;
   out_8722251082353876409[102] = 0.0;
   out_8722251082353876409[103] = 0.0;
   out_8722251082353876409[104] = 0.0;
   out_8722251082353876409[105] = 0.0;
   out_8722251082353876409[106] = 0.0;
   out_8722251082353876409[107] = 0.0;
   out_8722251082353876409[108] = 0.0;
   out_8722251082353876409[109] = 0.0;
   out_8722251082353876409[110] = 0.0;
   out_8722251082353876409[111] = 0.0;
   out_8722251082353876409[112] = 0.0;
   out_8722251082353876409[113] = 0.0;
   out_8722251082353876409[114] = 1.0;
   out_8722251082353876409[115] = 0.0;
   out_8722251082353876409[116] = 0.0;
   out_8722251082353876409[117] = 0.0;
   out_8722251082353876409[118] = 0.0;
   out_8722251082353876409[119] = 0.0;
   out_8722251082353876409[120] = 0.0;
   out_8722251082353876409[121] = 0.0;
   out_8722251082353876409[122] = 0.0;
   out_8722251082353876409[123] = 0.0;
   out_8722251082353876409[124] = 0.0;
   out_8722251082353876409[125] = 0.0;
   out_8722251082353876409[126] = 0.0;
   out_8722251082353876409[127] = 0.0;
   out_8722251082353876409[128] = 0.0;
   out_8722251082353876409[129] = 0.0;
   out_8722251082353876409[130] = 0.0;
   out_8722251082353876409[131] = 0.0;
   out_8722251082353876409[132] = 0.0;
   out_8722251082353876409[133] = 1.0;
   out_8722251082353876409[134] = 0.0;
   out_8722251082353876409[135] = 0.0;
   out_8722251082353876409[136] = 0.0;
   out_8722251082353876409[137] = 0.0;
   out_8722251082353876409[138] = 0.0;
   out_8722251082353876409[139] = 0.0;
   out_8722251082353876409[140] = 0.0;
   out_8722251082353876409[141] = 0.0;
   out_8722251082353876409[142] = 0.0;
   out_8722251082353876409[143] = 0.0;
   out_8722251082353876409[144] = 0.0;
   out_8722251082353876409[145] = 0.0;
   out_8722251082353876409[146] = 0.0;
   out_8722251082353876409[147] = 0.0;
   out_8722251082353876409[148] = 0.0;
   out_8722251082353876409[149] = 0.0;
   out_8722251082353876409[150] = 0.0;
   out_8722251082353876409[151] = 0.0;
   out_8722251082353876409[152] = 1.0;
   out_8722251082353876409[153] = 0.0;
   out_8722251082353876409[154] = 0.0;
   out_8722251082353876409[155] = 0.0;
   out_8722251082353876409[156] = 0.0;
   out_8722251082353876409[157] = 0.0;
   out_8722251082353876409[158] = 0.0;
   out_8722251082353876409[159] = 0.0;
   out_8722251082353876409[160] = 0.0;
   out_8722251082353876409[161] = 0.0;
   out_8722251082353876409[162] = 0.0;
   out_8722251082353876409[163] = 0.0;
   out_8722251082353876409[164] = 0.0;
   out_8722251082353876409[165] = 0.0;
   out_8722251082353876409[166] = 0.0;
   out_8722251082353876409[167] = 0.0;
   out_8722251082353876409[168] = 0.0;
   out_8722251082353876409[169] = 0.0;
   out_8722251082353876409[170] = 0.0;
   out_8722251082353876409[171] = 1.0;
   out_8722251082353876409[172] = 0.0;
   out_8722251082353876409[173] = 0.0;
   out_8722251082353876409[174] = 0.0;
   out_8722251082353876409[175] = 0.0;
   out_8722251082353876409[176] = 0.0;
   out_8722251082353876409[177] = 0.0;
   out_8722251082353876409[178] = 0.0;
   out_8722251082353876409[179] = 0.0;
   out_8722251082353876409[180] = 0.0;
   out_8722251082353876409[181] = 0.0;
   out_8722251082353876409[182] = 0.0;
   out_8722251082353876409[183] = 0.0;
   out_8722251082353876409[184] = 0.0;
   out_8722251082353876409[185] = 0.0;
   out_8722251082353876409[186] = 0.0;
   out_8722251082353876409[187] = 0.0;
   out_8722251082353876409[188] = 0.0;
   out_8722251082353876409[189] = 0.0;
   out_8722251082353876409[190] = 1.0;
   out_8722251082353876409[191] = 0.0;
   out_8722251082353876409[192] = 0.0;
   out_8722251082353876409[193] = 0.0;
   out_8722251082353876409[194] = 0.0;
   out_8722251082353876409[195] = 0.0;
   out_8722251082353876409[196] = 0.0;
   out_8722251082353876409[197] = 0.0;
   out_8722251082353876409[198] = 0.0;
   out_8722251082353876409[199] = 0.0;
   out_8722251082353876409[200] = 0.0;
   out_8722251082353876409[201] = 0.0;
   out_8722251082353876409[202] = 0.0;
   out_8722251082353876409[203] = 0.0;
   out_8722251082353876409[204] = 0.0;
   out_8722251082353876409[205] = 0.0;
   out_8722251082353876409[206] = 0.0;
   out_8722251082353876409[207] = 0.0;
   out_8722251082353876409[208] = 0.0;
   out_8722251082353876409[209] = 1.0;
   out_8722251082353876409[210] = 0.0;
   out_8722251082353876409[211] = 0.0;
   out_8722251082353876409[212] = 0.0;
   out_8722251082353876409[213] = 0.0;
   out_8722251082353876409[214] = 0.0;
   out_8722251082353876409[215] = 0.0;
   out_8722251082353876409[216] = 0.0;
   out_8722251082353876409[217] = 0.0;
   out_8722251082353876409[218] = 0.0;
   out_8722251082353876409[219] = 0.0;
   out_8722251082353876409[220] = 0.0;
   out_8722251082353876409[221] = 0.0;
   out_8722251082353876409[222] = 0.0;
   out_8722251082353876409[223] = 0.0;
   out_8722251082353876409[224] = 0.0;
   out_8722251082353876409[225] = 0.0;
   out_8722251082353876409[226] = 0.0;
   out_8722251082353876409[227] = 0.0;
   out_8722251082353876409[228] = 1.0;
   out_8722251082353876409[229] = 0.0;
   out_8722251082353876409[230] = 0.0;
   out_8722251082353876409[231] = 0.0;
   out_8722251082353876409[232] = 0.0;
   out_8722251082353876409[233] = 0.0;
   out_8722251082353876409[234] = 0.0;
   out_8722251082353876409[235] = 0.0;
   out_8722251082353876409[236] = 0.0;
   out_8722251082353876409[237] = 0.0;
   out_8722251082353876409[238] = 0.0;
   out_8722251082353876409[239] = 0.0;
   out_8722251082353876409[240] = 0.0;
   out_8722251082353876409[241] = 0.0;
   out_8722251082353876409[242] = 0.0;
   out_8722251082353876409[243] = 0.0;
   out_8722251082353876409[244] = 0.0;
   out_8722251082353876409[245] = 0.0;
   out_8722251082353876409[246] = 0.0;
   out_8722251082353876409[247] = 1.0;
   out_8722251082353876409[248] = 0.0;
   out_8722251082353876409[249] = 0.0;
   out_8722251082353876409[250] = 0.0;
   out_8722251082353876409[251] = 0.0;
   out_8722251082353876409[252] = 0.0;
   out_8722251082353876409[253] = 0.0;
   out_8722251082353876409[254] = 0.0;
   out_8722251082353876409[255] = 0.0;
   out_8722251082353876409[256] = 0.0;
   out_8722251082353876409[257] = 0.0;
   out_8722251082353876409[258] = 0.0;
   out_8722251082353876409[259] = 0.0;
   out_8722251082353876409[260] = 0.0;
   out_8722251082353876409[261] = 0.0;
   out_8722251082353876409[262] = 0.0;
   out_8722251082353876409[263] = 0.0;
   out_8722251082353876409[264] = 0.0;
   out_8722251082353876409[265] = 0.0;
   out_8722251082353876409[266] = 1.0;
   out_8722251082353876409[267] = 0.0;
   out_8722251082353876409[268] = 0.0;
   out_8722251082353876409[269] = 0.0;
   out_8722251082353876409[270] = 0.0;
   out_8722251082353876409[271] = 0.0;
   out_8722251082353876409[272] = 0.0;
   out_8722251082353876409[273] = 0.0;
   out_8722251082353876409[274] = 0.0;
   out_8722251082353876409[275] = 0.0;
   out_8722251082353876409[276] = 0.0;
   out_8722251082353876409[277] = 0.0;
   out_8722251082353876409[278] = 0.0;
   out_8722251082353876409[279] = 0.0;
   out_8722251082353876409[280] = 0.0;
   out_8722251082353876409[281] = 0.0;
   out_8722251082353876409[282] = 0.0;
   out_8722251082353876409[283] = 0.0;
   out_8722251082353876409[284] = 0.0;
   out_8722251082353876409[285] = 1.0;
   out_8722251082353876409[286] = 0.0;
   out_8722251082353876409[287] = 0.0;
   out_8722251082353876409[288] = 0.0;
   out_8722251082353876409[289] = 0.0;
   out_8722251082353876409[290] = 0.0;
   out_8722251082353876409[291] = 0.0;
   out_8722251082353876409[292] = 0.0;
   out_8722251082353876409[293] = 0.0;
   out_8722251082353876409[294] = 0.0;
   out_8722251082353876409[295] = 0.0;
   out_8722251082353876409[296] = 0.0;
   out_8722251082353876409[297] = 0.0;
   out_8722251082353876409[298] = 0.0;
   out_8722251082353876409[299] = 0.0;
   out_8722251082353876409[300] = 0.0;
   out_8722251082353876409[301] = 0.0;
   out_8722251082353876409[302] = 0.0;
   out_8722251082353876409[303] = 0.0;
   out_8722251082353876409[304] = 1.0;
   out_8722251082353876409[305] = 0.0;
   out_8722251082353876409[306] = 0.0;
   out_8722251082353876409[307] = 0.0;
   out_8722251082353876409[308] = 0.0;
   out_8722251082353876409[309] = 0.0;
   out_8722251082353876409[310] = 0.0;
   out_8722251082353876409[311] = 0.0;
   out_8722251082353876409[312] = 0.0;
   out_8722251082353876409[313] = 0.0;
   out_8722251082353876409[314] = 0.0;
   out_8722251082353876409[315] = 0.0;
   out_8722251082353876409[316] = 0.0;
   out_8722251082353876409[317] = 0.0;
   out_8722251082353876409[318] = 0.0;
   out_8722251082353876409[319] = 0.0;
   out_8722251082353876409[320] = 0.0;
   out_8722251082353876409[321] = 0.0;
   out_8722251082353876409[322] = 0.0;
   out_8722251082353876409[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_4714163458549476161) {
   out_4714163458549476161[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_4714163458549476161[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_4714163458549476161[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_4714163458549476161[3] = dt*state[12] + state[3];
   out_4714163458549476161[4] = dt*state[13] + state[4];
   out_4714163458549476161[5] = dt*state[14] + state[5];
   out_4714163458549476161[6] = state[6];
   out_4714163458549476161[7] = state[7];
   out_4714163458549476161[8] = state[8];
   out_4714163458549476161[9] = state[9];
   out_4714163458549476161[10] = state[10];
   out_4714163458549476161[11] = state[11];
   out_4714163458549476161[12] = state[12];
   out_4714163458549476161[13] = state[13];
   out_4714163458549476161[14] = state[14];
   out_4714163458549476161[15] = state[15];
   out_4714163458549476161[16] = state[16];
   out_4714163458549476161[17] = state[17];
}
void F_fun(double *state, double dt, double *out_6876357435450943996) {
   out_6876357435450943996[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6876357435450943996[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6876357435450943996[2] = 0;
   out_6876357435450943996[3] = 0;
   out_6876357435450943996[4] = 0;
   out_6876357435450943996[5] = 0;
   out_6876357435450943996[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6876357435450943996[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6876357435450943996[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6876357435450943996[9] = 0;
   out_6876357435450943996[10] = 0;
   out_6876357435450943996[11] = 0;
   out_6876357435450943996[12] = 0;
   out_6876357435450943996[13] = 0;
   out_6876357435450943996[14] = 0;
   out_6876357435450943996[15] = 0;
   out_6876357435450943996[16] = 0;
   out_6876357435450943996[17] = 0;
   out_6876357435450943996[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6876357435450943996[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6876357435450943996[20] = 0;
   out_6876357435450943996[21] = 0;
   out_6876357435450943996[22] = 0;
   out_6876357435450943996[23] = 0;
   out_6876357435450943996[24] = 0;
   out_6876357435450943996[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6876357435450943996[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6876357435450943996[27] = 0;
   out_6876357435450943996[28] = 0;
   out_6876357435450943996[29] = 0;
   out_6876357435450943996[30] = 0;
   out_6876357435450943996[31] = 0;
   out_6876357435450943996[32] = 0;
   out_6876357435450943996[33] = 0;
   out_6876357435450943996[34] = 0;
   out_6876357435450943996[35] = 0;
   out_6876357435450943996[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6876357435450943996[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6876357435450943996[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6876357435450943996[39] = 0;
   out_6876357435450943996[40] = 0;
   out_6876357435450943996[41] = 0;
   out_6876357435450943996[42] = 0;
   out_6876357435450943996[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6876357435450943996[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6876357435450943996[45] = 0;
   out_6876357435450943996[46] = 0;
   out_6876357435450943996[47] = 0;
   out_6876357435450943996[48] = 0;
   out_6876357435450943996[49] = 0;
   out_6876357435450943996[50] = 0;
   out_6876357435450943996[51] = 0;
   out_6876357435450943996[52] = 0;
   out_6876357435450943996[53] = 0;
   out_6876357435450943996[54] = 0;
   out_6876357435450943996[55] = 0;
   out_6876357435450943996[56] = 0;
   out_6876357435450943996[57] = 1;
   out_6876357435450943996[58] = 0;
   out_6876357435450943996[59] = 0;
   out_6876357435450943996[60] = 0;
   out_6876357435450943996[61] = 0;
   out_6876357435450943996[62] = 0;
   out_6876357435450943996[63] = 0;
   out_6876357435450943996[64] = 0;
   out_6876357435450943996[65] = 0;
   out_6876357435450943996[66] = dt;
   out_6876357435450943996[67] = 0;
   out_6876357435450943996[68] = 0;
   out_6876357435450943996[69] = 0;
   out_6876357435450943996[70] = 0;
   out_6876357435450943996[71] = 0;
   out_6876357435450943996[72] = 0;
   out_6876357435450943996[73] = 0;
   out_6876357435450943996[74] = 0;
   out_6876357435450943996[75] = 0;
   out_6876357435450943996[76] = 1;
   out_6876357435450943996[77] = 0;
   out_6876357435450943996[78] = 0;
   out_6876357435450943996[79] = 0;
   out_6876357435450943996[80] = 0;
   out_6876357435450943996[81] = 0;
   out_6876357435450943996[82] = 0;
   out_6876357435450943996[83] = 0;
   out_6876357435450943996[84] = 0;
   out_6876357435450943996[85] = dt;
   out_6876357435450943996[86] = 0;
   out_6876357435450943996[87] = 0;
   out_6876357435450943996[88] = 0;
   out_6876357435450943996[89] = 0;
   out_6876357435450943996[90] = 0;
   out_6876357435450943996[91] = 0;
   out_6876357435450943996[92] = 0;
   out_6876357435450943996[93] = 0;
   out_6876357435450943996[94] = 0;
   out_6876357435450943996[95] = 1;
   out_6876357435450943996[96] = 0;
   out_6876357435450943996[97] = 0;
   out_6876357435450943996[98] = 0;
   out_6876357435450943996[99] = 0;
   out_6876357435450943996[100] = 0;
   out_6876357435450943996[101] = 0;
   out_6876357435450943996[102] = 0;
   out_6876357435450943996[103] = 0;
   out_6876357435450943996[104] = dt;
   out_6876357435450943996[105] = 0;
   out_6876357435450943996[106] = 0;
   out_6876357435450943996[107] = 0;
   out_6876357435450943996[108] = 0;
   out_6876357435450943996[109] = 0;
   out_6876357435450943996[110] = 0;
   out_6876357435450943996[111] = 0;
   out_6876357435450943996[112] = 0;
   out_6876357435450943996[113] = 0;
   out_6876357435450943996[114] = 1;
   out_6876357435450943996[115] = 0;
   out_6876357435450943996[116] = 0;
   out_6876357435450943996[117] = 0;
   out_6876357435450943996[118] = 0;
   out_6876357435450943996[119] = 0;
   out_6876357435450943996[120] = 0;
   out_6876357435450943996[121] = 0;
   out_6876357435450943996[122] = 0;
   out_6876357435450943996[123] = 0;
   out_6876357435450943996[124] = 0;
   out_6876357435450943996[125] = 0;
   out_6876357435450943996[126] = 0;
   out_6876357435450943996[127] = 0;
   out_6876357435450943996[128] = 0;
   out_6876357435450943996[129] = 0;
   out_6876357435450943996[130] = 0;
   out_6876357435450943996[131] = 0;
   out_6876357435450943996[132] = 0;
   out_6876357435450943996[133] = 1;
   out_6876357435450943996[134] = 0;
   out_6876357435450943996[135] = 0;
   out_6876357435450943996[136] = 0;
   out_6876357435450943996[137] = 0;
   out_6876357435450943996[138] = 0;
   out_6876357435450943996[139] = 0;
   out_6876357435450943996[140] = 0;
   out_6876357435450943996[141] = 0;
   out_6876357435450943996[142] = 0;
   out_6876357435450943996[143] = 0;
   out_6876357435450943996[144] = 0;
   out_6876357435450943996[145] = 0;
   out_6876357435450943996[146] = 0;
   out_6876357435450943996[147] = 0;
   out_6876357435450943996[148] = 0;
   out_6876357435450943996[149] = 0;
   out_6876357435450943996[150] = 0;
   out_6876357435450943996[151] = 0;
   out_6876357435450943996[152] = 1;
   out_6876357435450943996[153] = 0;
   out_6876357435450943996[154] = 0;
   out_6876357435450943996[155] = 0;
   out_6876357435450943996[156] = 0;
   out_6876357435450943996[157] = 0;
   out_6876357435450943996[158] = 0;
   out_6876357435450943996[159] = 0;
   out_6876357435450943996[160] = 0;
   out_6876357435450943996[161] = 0;
   out_6876357435450943996[162] = 0;
   out_6876357435450943996[163] = 0;
   out_6876357435450943996[164] = 0;
   out_6876357435450943996[165] = 0;
   out_6876357435450943996[166] = 0;
   out_6876357435450943996[167] = 0;
   out_6876357435450943996[168] = 0;
   out_6876357435450943996[169] = 0;
   out_6876357435450943996[170] = 0;
   out_6876357435450943996[171] = 1;
   out_6876357435450943996[172] = 0;
   out_6876357435450943996[173] = 0;
   out_6876357435450943996[174] = 0;
   out_6876357435450943996[175] = 0;
   out_6876357435450943996[176] = 0;
   out_6876357435450943996[177] = 0;
   out_6876357435450943996[178] = 0;
   out_6876357435450943996[179] = 0;
   out_6876357435450943996[180] = 0;
   out_6876357435450943996[181] = 0;
   out_6876357435450943996[182] = 0;
   out_6876357435450943996[183] = 0;
   out_6876357435450943996[184] = 0;
   out_6876357435450943996[185] = 0;
   out_6876357435450943996[186] = 0;
   out_6876357435450943996[187] = 0;
   out_6876357435450943996[188] = 0;
   out_6876357435450943996[189] = 0;
   out_6876357435450943996[190] = 1;
   out_6876357435450943996[191] = 0;
   out_6876357435450943996[192] = 0;
   out_6876357435450943996[193] = 0;
   out_6876357435450943996[194] = 0;
   out_6876357435450943996[195] = 0;
   out_6876357435450943996[196] = 0;
   out_6876357435450943996[197] = 0;
   out_6876357435450943996[198] = 0;
   out_6876357435450943996[199] = 0;
   out_6876357435450943996[200] = 0;
   out_6876357435450943996[201] = 0;
   out_6876357435450943996[202] = 0;
   out_6876357435450943996[203] = 0;
   out_6876357435450943996[204] = 0;
   out_6876357435450943996[205] = 0;
   out_6876357435450943996[206] = 0;
   out_6876357435450943996[207] = 0;
   out_6876357435450943996[208] = 0;
   out_6876357435450943996[209] = 1;
   out_6876357435450943996[210] = 0;
   out_6876357435450943996[211] = 0;
   out_6876357435450943996[212] = 0;
   out_6876357435450943996[213] = 0;
   out_6876357435450943996[214] = 0;
   out_6876357435450943996[215] = 0;
   out_6876357435450943996[216] = 0;
   out_6876357435450943996[217] = 0;
   out_6876357435450943996[218] = 0;
   out_6876357435450943996[219] = 0;
   out_6876357435450943996[220] = 0;
   out_6876357435450943996[221] = 0;
   out_6876357435450943996[222] = 0;
   out_6876357435450943996[223] = 0;
   out_6876357435450943996[224] = 0;
   out_6876357435450943996[225] = 0;
   out_6876357435450943996[226] = 0;
   out_6876357435450943996[227] = 0;
   out_6876357435450943996[228] = 1;
   out_6876357435450943996[229] = 0;
   out_6876357435450943996[230] = 0;
   out_6876357435450943996[231] = 0;
   out_6876357435450943996[232] = 0;
   out_6876357435450943996[233] = 0;
   out_6876357435450943996[234] = 0;
   out_6876357435450943996[235] = 0;
   out_6876357435450943996[236] = 0;
   out_6876357435450943996[237] = 0;
   out_6876357435450943996[238] = 0;
   out_6876357435450943996[239] = 0;
   out_6876357435450943996[240] = 0;
   out_6876357435450943996[241] = 0;
   out_6876357435450943996[242] = 0;
   out_6876357435450943996[243] = 0;
   out_6876357435450943996[244] = 0;
   out_6876357435450943996[245] = 0;
   out_6876357435450943996[246] = 0;
   out_6876357435450943996[247] = 1;
   out_6876357435450943996[248] = 0;
   out_6876357435450943996[249] = 0;
   out_6876357435450943996[250] = 0;
   out_6876357435450943996[251] = 0;
   out_6876357435450943996[252] = 0;
   out_6876357435450943996[253] = 0;
   out_6876357435450943996[254] = 0;
   out_6876357435450943996[255] = 0;
   out_6876357435450943996[256] = 0;
   out_6876357435450943996[257] = 0;
   out_6876357435450943996[258] = 0;
   out_6876357435450943996[259] = 0;
   out_6876357435450943996[260] = 0;
   out_6876357435450943996[261] = 0;
   out_6876357435450943996[262] = 0;
   out_6876357435450943996[263] = 0;
   out_6876357435450943996[264] = 0;
   out_6876357435450943996[265] = 0;
   out_6876357435450943996[266] = 1;
   out_6876357435450943996[267] = 0;
   out_6876357435450943996[268] = 0;
   out_6876357435450943996[269] = 0;
   out_6876357435450943996[270] = 0;
   out_6876357435450943996[271] = 0;
   out_6876357435450943996[272] = 0;
   out_6876357435450943996[273] = 0;
   out_6876357435450943996[274] = 0;
   out_6876357435450943996[275] = 0;
   out_6876357435450943996[276] = 0;
   out_6876357435450943996[277] = 0;
   out_6876357435450943996[278] = 0;
   out_6876357435450943996[279] = 0;
   out_6876357435450943996[280] = 0;
   out_6876357435450943996[281] = 0;
   out_6876357435450943996[282] = 0;
   out_6876357435450943996[283] = 0;
   out_6876357435450943996[284] = 0;
   out_6876357435450943996[285] = 1;
   out_6876357435450943996[286] = 0;
   out_6876357435450943996[287] = 0;
   out_6876357435450943996[288] = 0;
   out_6876357435450943996[289] = 0;
   out_6876357435450943996[290] = 0;
   out_6876357435450943996[291] = 0;
   out_6876357435450943996[292] = 0;
   out_6876357435450943996[293] = 0;
   out_6876357435450943996[294] = 0;
   out_6876357435450943996[295] = 0;
   out_6876357435450943996[296] = 0;
   out_6876357435450943996[297] = 0;
   out_6876357435450943996[298] = 0;
   out_6876357435450943996[299] = 0;
   out_6876357435450943996[300] = 0;
   out_6876357435450943996[301] = 0;
   out_6876357435450943996[302] = 0;
   out_6876357435450943996[303] = 0;
   out_6876357435450943996[304] = 1;
   out_6876357435450943996[305] = 0;
   out_6876357435450943996[306] = 0;
   out_6876357435450943996[307] = 0;
   out_6876357435450943996[308] = 0;
   out_6876357435450943996[309] = 0;
   out_6876357435450943996[310] = 0;
   out_6876357435450943996[311] = 0;
   out_6876357435450943996[312] = 0;
   out_6876357435450943996[313] = 0;
   out_6876357435450943996[314] = 0;
   out_6876357435450943996[315] = 0;
   out_6876357435450943996[316] = 0;
   out_6876357435450943996[317] = 0;
   out_6876357435450943996[318] = 0;
   out_6876357435450943996[319] = 0;
   out_6876357435450943996[320] = 0;
   out_6876357435450943996[321] = 0;
   out_6876357435450943996[322] = 0;
   out_6876357435450943996[323] = 1;
}
void h_4(double *state, double *unused, double *out_2664847847564918002) {
   out_2664847847564918002[0] = state[6] + state[9];
   out_2664847847564918002[1] = state[7] + state[10];
   out_2664847847564918002[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_2874169275601917688) {
   out_2874169275601917688[0] = 0;
   out_2874169275601917688[1] = 0;
   out_2874169275601917688[2] = 0;
   out_2874169275601917688[3] = 0;
   out_2874169275601917688[4] = 0;
   out_2874169275601917688[5] = 0;
   out_2874169275601917688[6] = 1;
   out_2874169275601917688[7] = 0;
   out_2874169275601917688[8] = 0;
   out_2874169275601917688[9] = 1;
   out_2874169275601917688[10] = 0;
   out_2874169275601917688[11] = 0;
   out_2874169275601917688[12] = 0;
   out_2874169275601917688[13] = 0;
   out_2874169275601917688[14] = 0;
   out_2874169275601917688[15] = 0;
   out_2874169275601917688[16] = 0;
   out_2874169275601917688[17] = 0;
   out_2874169275601917688[18] = 0;
   out_2874169275601917688[19] = 0;
   out_2874169275601917688[20] = 0;
   out_2874169275601917688[21] = 0;
   out_2874169275601917688[22] = 0;
   out_2874169275601917688[23] = 0;
   out_2874169275601917688[24] = 0;
   out_2874169275601917688[25] = 1;
   out_2874169275601917688[26] = 0;
   out_2874169275601917688[27] = 0;
   out_2874169275601917688[28] = 1;
   out_2874169275601917688[29] = 0;
   out_2874169275601917688[30] = 0;
   out_2874169275601917688[31] = 0;
   out_2874169275601917688[32] = 0;
   out_2874169275601917688[33] = 0;
   out_2874169275601917688[34] = 0;
   out_2874169275601917688[35] = 0;
   out_2874169275601917688[36] = 0;
   out_2874169275601917688[37] = 0;
   out_2874169275601917688[38] = 0;
   out_2874169275601917688[39] = 0;
   out_2874169275601917688[40] = 0;
   out_2874169275601917688[41] = 0;
   out_2874169275601917688[42] = 0;
   out_2874169275601917688[43] = 0;
   out_2874169275601917688[44] = 1;
   out_2874169275601917688[45] = 0;
   out_2874169275601917688[46] = 0;
   out_2874169275601917688[47] = 1;
   out_2874169275601917688[48] = 0;
   out_2874169275601917688[49] = 0;
   out_2874169275601917688[50] = 0;
   out_2874169275601917688[51] = 0;
   out_2874169275601917688[52] = 0;
   out_2874169275601917688[53] = 0;
}
void h_10(double *state, double *unused, double *out_4567694241757021524) {
   out_4567694241757021524[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_4567694241757021524[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_4567694241757021524[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_8769282670887012408) {
   out_8769282670887012408[0] = 0;
   out_8769282670887012408[1] = 9.8100000000000005*cos(state[1]);
   out_8769282670887012408[2] = 0;
   out_8769282670887012408[3] = 0;
   out_8769282670887012408[4] = -state[8];
   out_8769282670887012408[5] = state[7];
   out_8769282670887012408[6] = 0;
   out_8769282670887012408[7] = state[5];
   out_8769282670887012408[8] = -state[4];
   out_8769282670887012408[9] = 0;
   out_8769282670887012408[10] = 0;
   out_8769282670887012408[11] = 0;
   out_8769282670887012408[12] = 1;
   out_8769282670887012408[13] = 0;
   out_8769282670887012408[14] = 0;
   out_8769282670887012408[15] = 1;
   out_8769282670887012408[16] = 0;
   out_8769282670887012408[17] = 0;
   out_8769282670887012408[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_8769282670887012408[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_8769282670887012408[20] = 0;
   out_8769282670887012408[21] = state[8];
   out_8769282670887012408[22] = 0;
   out_8769282670887012408[23] = -state[6];
   out_8769282670887012408[24] = -state[5];
   out_8769282670887012408[25] = 0;
   out_8769282670887012408[26] = state[3];
   out_8769282670887012408[27] = 0;
   out_8769282670887012408[28] = 0;
   out_8769282670887012408[29] = 0;
   out_8769282670887012408[30] = 0;
   out_8769282670887012408[31] = 1;
   out_8769282670887012408[32] = 0;
   out_8769282670887012408[33] = 0;
   out_8769282670887012408[34] = 1;
   out_8769282670887012408[35] = 0;
   out_8769282670887012408[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_8769282670887012408[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_8769282670887012408[38] = 0;
   out_8769282670887012408[39] = -state[7];
   out_8769282670887012408[40] = state[6];
   out_8769282670887012408[41] = 0;
   out_8769282670887012408[42] = state[4];
   out_8769282670887012408[43] = -state[3];
   out_8769282670887012408[44] = 0;
   out_8769282670887012408[45] = 0;
   out_8769282670887012408[46] = 0;
   out_8769282670887012408[47] = 0;
   out_8769282670887012408[48] = 0;
   out_8769282670887012408[49] = 0;
   out_8769282670887012408[50] = 1;
   out_8769282670887012408[51] = 0;
   out_8769282670887012408[52] = 0;
   out_8769282670887012408[53] = 1;
}
void h_13(double *state, double *unused, double *out_8407407787841150071) {
   out_8407407787841150071[0] = state[3];
   out_8407407787841150071[1] = state[4];
   out_8407407787841150071[2] = state[5];
}
void H_13(double *state, double *unused, double *out_6086443100934250489) {
   out_6086443100934250489[0] = 0;
   out_6086443100934250489[1] = 0;
   out_6086443100934250489[2] = 0;
   out_6086443100934250489[3] = 1;
   out_6086443100934250489[4] = 0;
   out_6086443100934250489[5] = 0;
   out_6086443100934250489[6] = 0;
   out_6086443100934250489[7] = 0;
   out_6086443100934250489[8] = 0;
   out_6086443100934250489[9] = 0;
   out_6086443100934250489[10] = 0;
   out_6086443100934250489[11] = 0;
   out_6086443100934250489[12] = 0;
   out_6086443100934250489[13] = 0;
   out_6086443100934250489[14] = 0;
   out_6086443100934250489[15] = 0;
   out_6086443100934250489[16] = 0;
   out_6086443100934250489[17] = 0;
   out_6086443100934250489[18] = 0;
   out_6086443100934250489[19] = 0;
   out_6086443100934250489[20] = 0;
   out_6086443100934250489[21] = 0;
   out_6086443100934250489[22] = 1;
   out_6086443100934250489[23] = 0;
   out_6086443100934250489[24] = 0;
   out_6086443100934250489[25] = 0;
   out_6086443100934250489[26] = 0;
   out_6086443100934250489[27] = 0;
   out_6086443100934250489[28] = 0;
   out_6086443100934250489[29] = 0;
   out_6086443100934250489[30] = 0;
   out_6086443100934250489[31] = 0;
   out_6086443100934250489[32] = 0;
   out_6086443100934250489[33] = 0;
   out_6086443100934250489[34] = 0;
   out_6086443100934250489[35] = 0;
   out_6086443100934250489[36] = 0;
   out_6086443100934250489[37] = 0;
   out_6086443100934250489[38] = 0;
   out_6086443100934250489[39] = 0;
   out_6086443100934250489[40] = 0;
   out_6086443100934250489[41] = 1;
   out_6086443100934250489[42] = 0;
   out_6086443100934250489[43] = 0;
   out_6086443100934250489[44] = 0;
   out_6086443100934250489[45] = 0;
   out_6086443100934250489[46] = 0;
   out_6086443100934250489[47] = 0;
   out_6086443100934250489[48] = 0;
   out_6086443100934250489[49] = 0;
   out_6086443100934250489[50] = 0;
   out_6086443100934250489[51] = 0;
   out_6086443100934250489[52] = 0;
   out_6086443100934250489[53] = 0;
}
void h_14(double *state, double *unused, double *out_6822344208160267208) {
   out_6822344208160267208[0] = state[6];
   out_6822344208160267208[1] = state[7];
   out_6822344208160267208[2] = state[8];
}
void H_14(double *state, double *unused, double *out_6837410131941402217) {
   out_6837410131941402217[0] = 0;
   out_6837410131941402217[1] = 0;
   out_6837410131941402217[2] = 0;
   out_6837410131941402217[3] = 0;
   out_6837410131941402217[4] = 0;
   out_6837410131941402217[5] = 0;
   out_6837410131941402217[6] = 1;
   out_6837410131941402217[7] = 0;
   out_6837410131941402217[8] = 0;
   out_6837410131941402217[9] = 0;
   out_6837410131941402217[10] = 0;
   out_6837410131941402217[11] = 0;
   out_6837410131941402217[12] = 0;
   out_6837410131941402217[13] = 0;
   out_6837410131941402217[14] = 0;
   out_6837410131941402217[15] = 0;
   out_6837410131941402217[16] = 0;
   out_6837410131941402217[17] = 0;
   out_6837410131941402217[18] = 0;
   out_6837410131941402217[19] = 0;
   out_6837410131941402217[20] = 0;
   out_6837410131941402217[21] = 0;
   out_6837410131941402217[22] = 0;
   out_6837410131941402217[23] = 0;
   out_6837410131941402217[24] = 0;
   out_6837410131941402217[25] = 1;
   out_6837410131941402217[26] = 0;
   out_6837410131941402217[27] = 0;
   out_6837410131941402217[28] = 0;
   out_6837410131941402217[29] = 0;
   out_6837410131941402217[30] = 0;
   out_6837410131941402217[31] = 0;
   out_6837410131941402217[32] = 0;
   out_6837410131941402217[33] = 0;
   out_6837410131941402217[34] = 0;
   out_6837410131941402217[35] = 0;
   out_6837410131941402217[36] = 0;
   out_6837410131941402217[37] = 0;
   out_6837410131941402217[38] = 0;
   out_6837410131941402217[39] = 0;
   out_6837410131941402217[40] = 0;
   out_6837410131941402217[41] = 0;
   out_6837410131941402217[42] = 0;
   out_6837410131941402217[43] = 0;
   out_6837410131941402217[44] = 1;
   out_6837410131941402217[45] = 0;
   out_6837410131941402217[46] = 0;
   out_6837410131941402217[47] = 0;
   out_6837410131941402217[48] = 0;
   out_6837410131941402217[49] = 0;
   out_6837410131941402217[50] = 0;
   out_6837410131941402217[51] = 0;
   out_6837410131941402217[52] = 0;
   out_6837410131941402217[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_1413992366957130493) {
  err_fun(nom_x, delta_x, out_1413992366957130493);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_6021798224057677839) {
  inv_err_fun(nom_x, true_x, out_6021798224057677839);
}
void pose_H_mod_fun(double *state, double *out_8722251082353876409) {
  H_mod_fun(state, out_8722251082353876409);
}
void pose_f_fun(double *state, double dt, double *out_4714163458549476161) {
  f_fun(state,  dt, out_4714163458549476161);
}
void pose_F_fun(double *state, double dt, double *out_6876357435450943996) {
  F_fun(state,  dt, out_6876357435450943996);
}
void pose_h_4(double *state, double *unused, double *out_2664847847564918002) {
  h_4(state, unused, out_2664847847564918002);
}
void pose_H_4(double *state, double *unused, double *out_2874169275601917688) {
  H_4(state, unused, out_2874169275601917688);
}
void pose_h_10(double *state, double *unused, double *out_4567694241757021524) {
  h_10(state, unused, out_4567694241757021524);
}
void pose_H_10(double *state, double *unused, double *out_8769282670887012408) {
  H_10(state, unused, out_8769282670887012408);
}
void pose_h_13(double *state, double *unused, double *out_8407407787841150071) {
  h_13(state, unused, out_8407407787841150071);
}
void pose_H_13(double *state, double *unused, double *out_6086443100934250489) {
  H_13(state, unused, out_6086443100934250489);
}
void pose_h_14(double *state, double *unused, double *out_6822344208160267208) {
  h_14(state, unused, out_6822344208160267208);
}
void pose_H_14(double *state, double *unused, double *out_6837410131941402217) {
  H_14(state, unused, out_6837410131941402217);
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
