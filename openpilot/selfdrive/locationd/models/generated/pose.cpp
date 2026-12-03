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
void err_fun(double *nom_x, double *delta_x, double *out_6572232961188805593) {
   out_6572232961188805593[0] = delta_x[0] + nom_x[0];
   out_6572232961188805593[1] = delta_x[1] + nom_x[1];
   out_6572232961188805593[2] = delta_x[2] + nom_x[2];
   out_6572232961188805593[3] = delta_x[3] + nom_x[3];
   out_6572232961188805593[4] = delta_x[4] + nom_x[4];
   out_6572232961188805593[5] = delta_x[5] + nom_x[5];
   out_6572232961188805593[6] = delta_x[6] + nom_x[6];
   out_6572232961188805593[7] = delta_x[7] + nom_x[7];
   out_6572232961188805593[8] = delta_x[8] + nom_x[8];
   out_6572232961188805593[9] = delta_x[9] + nom_x[9];
   out_6572232961188805593[10] = delta_x[10] + nom_x[10];
   out_6572232961188805593[11] = delta_x[11] + nom_x[11];
   out_6572232961188805593[12] = delta_x[12] + nom_x[12];
   out_6572232961188805593[13] = delta_x[13] + nom_x[13];
   out_6572232961188805593[14] = delta_x[14] + nom_x[14];
   out_6572232961188805593[15] = delta_x[15] + nom_x[15];
   out_6572232961188805593[16] = delta_x[16] + nom_x[16];
   out_6572232961188805593[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_6961644705660497760) {
   out_6961644705660497760[0] = -nom_x[0] + true_x[0];
   out_6961644705660497760[1] = -nom_x[1] + true_x[1];
   out_6961644705660497760[2] = -nom_x[2] + true_x[2];
   out_6961644705660497760[3] = -nom_x[3] + true_x[3];
   out_6961644705660497760[4] = -nom_x[4] + true_x[4];
   out_6961644705660497760[5] = -nom_x[5] + true_x[5];
   out_6961644705660497760[6] = -nom_x[6] + true_x[6];
   out_6961644705660497760[7] = -nom_x[7] + true_x[7];
   out_6961644705660497760[8] = -nom_x[8] + true_x[8];
   out_6961644705660497760[9] = -nom_x[9] + true_x[9];
   out_6961644705660497760[10] = -nom_x[10] + true_x[10];
   out_6961644705660497760[11] = -nom_x[11] + true_x[11];
   out_6961644705660497760[12] = -nom_x[12] + true_x[12];
   out_6961644705660497760[13] = -nom_x[13] + true_x[13];
   out_6961644705660497760[14] = -nom_x[14] + true_x[14];
   out_6961644705660497760[15] = -nom_x[15] + true_x[15];
   out_6961644705660497760[16] = -nom_x[16] + true_x[16];
   out_6961644705660497760[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_8239720543617185327) {
   out_8239720543617185327[0] = 1.0;
   out_8239720543617185327[1] = 0.0;
   out_8239720543617185327[2] = 0.0;
   out_8239720543617185327[3] = 0.0;
   out_8239720543617185327[4] = 0.0;
   out_8239720543617185327[5] = 0.0;
   out_8239720543617185327[6] = 0.0;
   out_8239720543617185327[7] = 0.0;
   out_8239720543617185327[8] = 0.0;
   out_8239720543617185327[9] = 0.0;
   out_8239720543617185327[10] = 0.0;
   out_8239720543617185327[11] = 0.0;
   out_8239720543617185327[12] = 0.0;
   out_8239720543617185327[13] = 0.0;
   out_8239720543617185327[14] = 0.0;
   out_8239720543617185327[15] = 0.0;
   out_8239720543617185327[16] = 0.0;
   out_8239720543617185327[17] = 0.0;
   out_8239720543617185327[18] = 0.0;
   out_8239720543617185327[19] = 1.0;
   out_8239720543617185327[20] = 0.0;
   out_8239720543617185327[21] = 0.0;
   out_8239720543617185327[22] = 0.0;
   out_8239720543617185327[23] = 0.0;
   out_8239720543617185327[24] = 0.0;
   out_8239720543617185327[25] = 0.0;
   out_8239720543617185327[26] = 0.0;
   out_8239720543617185327[27] = 0.0;
   out_8239720543617185327[28] = 0.0;
   out_8239720543617185327[29] = 0.0;
   out_8239720543617185327[30] = 0.0;
   out_8239720543617185327[31] = 0.0;
   out_8239720543617185327[32] = 0.0;
   out_8239720543617185327[33] = 0.0;
   out_8239720543617185327[34] = 0.0;
   out_8239720543617185327[35] = 0.0;
   out_8239720543617185327[36] = 0.0;
   out_8239720543617185327[37] = 0.0;
   out_8239720543617185327[38] = 1.0;
   out_8239720543617185327[39] = 0.0;
   out_8239720543617185327[40] = 0.0;
   out_8239720543617185327[41] = 0.0;
   out_8239720543617185327[42] = 0.0;
   out_8239720543617185327[43] = 0.0;
   out_8239720543617185327[44] = 0.0;
   out_8239720543617185327[45] = 0.0;
   out_8239720543617185327[46] = 0.0;
   out_8239720543617185327[47] = 0.0;
   out_8239720543617185327[48] = 0.0;
   out_8239720543617185327[49] = 0.0;
   out_8239720543617185327[50] = 0.0;
   out_8239720543617185327[51] = 0.0;
   out_8239720543617185327[52] = 0.0;
   out_8239720543617185327[53] = 0.0;
   out_8239720543617185327[54] = 0.0;
   out_8239720543617185327[55] = 0.0;
   out_8239720543617185327[56] = 0.0;
   out_8239720543617185327[57] = 1.0;
   out_8239720543617185327[58] = 0.0;
   out_8239720543617185327[59] = 0.0;
   out_8239720543617185327[60] = 0.0;
   out_8239720543617185327[61] = 0.0;
   out_8239720543617185327[62] = 0.0;
   out_8239720543617185327[63] = 0.0;
   out_8239720543617185327[64] = 0.0;
   out_8239720543617185327[65] = 0.0;
   out_8239720543617185327[66] = 0.0;
   out_8239720543617185327[67] = 0.0;
   out_8239720543617185327[68] = 0.0;
   out_8239720543617185327[69] = 0.0;
   out_8239720543617185327[70] = 0.0;
   out_8239720543617185327[71] = 0.0;
   out_8239720543617185327[72] = 0.0;
   out_8239720543617185327[73] = 0.0;
   out_8239720543617185327[74] = 0.0;
   out_8239720543617185327[75] = 0.0;
   out_8239720543617185327[76] = 1.0;
   out_8239720543617185327[77] = 0.0;
   out_8239720543617185327[78] = 0.0;
   out_8239720543617185327[79] = 0.0;
   out_8239720543617185327[80] = 0.0;
   out_8239720543617185327[81] = 0.0;
   out_8239720543617185327[82] = 0.0;
   out_8239720543617185327[83] = 0.0;
   out_8239720543617185327[84] = 0.0;
   out_8239720543617185327[85] = 0.0;
   out_8239720543617185327[86] = 0.0;
   out_8239720543617185327[87] = 0.0;
   out_8239720543617185327[88] = 0.0;
   out_8239720543617185327[89] = 0.0;
   out_8239720543617185327[90] = 0.0;
   out_8239720543617185327[91] = 0.0;
   out_8239720543617185327[92] = 0.0;
   out_8239720543617185327[93] = 0.0;
   out_8239720543617185327[94] = 0.0;
   out_8239720543617185327[95] = 1.0;
   out_8239720543617185327[96] = 0.0;
   out_8239720543617185327[97] = 0.0;
   out_8239720543617185327[98] = 0.0;
   out_8239720543617185327[99] = 0.0;
   out_8239720543617185327[100] = 0.0;
   out_8239720543617185327[101] = 0.0;
   out_8239720543617185327[102] = 0.0;
   out_8239720543617185327[103] = 0.0;
   out_8239720543617185327[104] = 0.0;
   out_8239720543617185327[105] = 0.0;
   out_8239720543617185327[106] = 0.0;
   out_8239720543617185327[107] = 0.0;
   out_8239720543617185327[108] = 0.0;
   out_8239720543617185327[109] = 0.0;
   out_8239720543617185327[110] = 0.0;
   out_8239720543617185327[111] = 0.0;
   out_8239720543617185327[112] = 0.0;
   out_8239720543617185327[113] = 0.0;
   out_8239720543617185327[114] = 1.0;
   out_8239720543617185327[115] = 0.0;
   out_8239720543617185327[116] = 0.0;
   out_8239720543617185327[117] = 0.0;
   out_8239720543617185327[118] = 0.0;
   out_8239720543617185327[119] = 0.0;
   out_8239720543617185327[120] = 0.0;
   out_8239720543617185327[121] = 0.0;
   out_8239720543617185327[122] = 0.0;
   out_8239720543617185327[123] = 0.0;
   out_8239720543617185327[124] = 0.0;
   out_8239720543617185327[125] = 0.0;
   out_8239720543617185327[126] = 0.0;
   out_8239720543617185327[127] = 0.0;
   out_8239720543617185327[128] = 0.0;
   out_8239720543617185327[129] = 0.0;
   out_8239720543617185327[130] = 0.0;
   out_8239720543617185327[131] = 0.0;
   out_8239720543617185327[132] = 0.0;
   out_8239720543617185327[133] = 1.0;
   out_8239720543617185327[134] = 0.0;
   out_8239720543617185327[135] = 0.0;
   out_8239720543617185327[136] = 0.0;
   out_8239720543617185327[137] = 0.0;
   out_8239720543617185327[138] = 0.0;
   out_8239720543617185327[139] = 0.0;
   out_8239720543617185327[140] = 0.0;
   out_8239720543617185327[141] = 0.0;
   out_8239720543617185327[142] = 0.0;
   out_8239720543617185327[143] = 0.0;
   out_8239720543617185327[144] = 0.0;
   out_8239720543617185327[145] = 0.0;
   out_8239720543617185327[146] = 0.0;
   out_8239720543617185327[147] = 0.0;
   out_8239720543617185327[148] = 0.0;
   out_8239720543617185327[149] = 0.0;
   out_8239720543617185327[150] = 0.0;
   out_8239720543617185327[151] = 0.0;
   out_8239720543617185327[152] = 1.0;
   out_8239720543617185327[153] = 0.0;
   out_8239720543617185327[154] = 0.0;
   out_8239720543617185327[155] = 0.0;
   out_8239720543617185327[156] = 0.0;
   out_8239720543617185327[157] = 0.0;
   out_8239720543617185327[158] = 0.0;
   out_8239720543617185327[159] = 0.0;
   out_8239720543617185327[160] = 0.0;
   out_8239720543617185327[161] = 0.0;
   out_8239720543617185327[162] = 0.0;
   out_8239720543617185327[163] = 0.0;
   out_8239720543617185327[164] = 0.0;
   out_8239720543617185327[165] = 0.0;
   out_8239720543617185327[166] = 0.0;
   out_8239720543617185327[167] = 0.0;
   out_8239720543617185327[168] = 0.0;
   out_8239720543617185327[169] = 0.0;
   out_8239720543617185327[170] = 0.0;
   out_8239720543617185327[171] = 1.0;
   out_8239720543617185327[172] = 0.0;
   out_8239720543617185327[173] = 0.0;
   out_8239720543617185327[174] = 0.0;
   out_8239720543617185327[175] = 0.0;
   out_8239720543617185327[176] = 0.0;
   out_8239720543617185327[177] = 0.0;
   out_8239720543617185327[178] = 0.0;
   out_8239720543617185327[179] = 0.0;
   out_8239720543617185327[180] = 0.0;
   out_8239720543617185327[181] = 0.0;
   out_8239720543617185327[182] = 0.0;
   out_8239720543617185327[183] = 0.0;
   out_8239720543617185327[184] = 0.0;
   out_8239720543617185327[185] = 0.0;
   out_8239720543617185327[186] = 0.0;
   out_8239720543617185327[187] = 0.0;
   out_8239720543617185327[188] = 0.0;
   out_8239720543617185327[189] = 0.0;
   out_8239720543617185327[190] = 1.0;
   out_8239720543617185327[191] = 0.0;
   out_8239720543617185327[192] = 0.0;
   out_8239720543617185327[193] = 0.0;
   out_8239720543617185327[194] = 0.0;
   out_8239720543617185327[195] = 0.0;
   out_8239720543617185327[196] = 0.0;
   out_8239720543617185327[197] = 0.0;
   out_8239720543617185327[198] = 0.0;
   out_8239720543617185327[199] = 0.0;
   out_8239720543617185327[200] = 0.0;
   out_8239720543617185327[201] = 0.0;
   out_8239720543617185327[202] = 0.0;
   out_8239720543617185327[203] = 0.0;
   out_8239720543617185327[204] = 0.0;
   out_8239720543617185327[205] = 0.0;
   out_8239720543617185327[206] = 0.0;
   out_8239720543617185327[207] = 0.0;
   out_8239720543617185327[208] = 0.0;
   out_8239720543617185327[209] = 1.0;
   out_8239720543617185327[210] = 0.0;
   out_8239720543617185327[211] = 0.0;
   out_8239720543617185327[212] = 0.0;
   out_8239720543617185327[213] = 0.0;
   out_8239720543617185327[214] = 0.0;
   out_8239720543617185327[215] = 0.0;
   out_8239720543617185327[216] = 0.0;
   out_8239720543617185327[217] = 0.0;
   out_8239720543617185327[218] = 0.0;
   out_8239720543617185327[219] = 0.0;
   out_8239720543617185327[220] = 0.0;
   out_8239720543617185327[221] = 0.0;
   out_8239720543617185327[222] = 0.0;
   out_8239720543617185327[223] = 0.0;
   out_8239720543617185327[224] = 0.0;
   out_8239720543617185327[225] = 0.0;
   out_8239720543617185327[226] = 0.0;
   out_8239720543617185327[227] = 0.0;
   out_8239720543617185327[228] = 1.0;
   out_8239720543617185327[229] = 0.0;
   out_8239720543617185327[230] = 0.0;
   out_8239720543617185327[231] = 0.0;
   out_8239720543617185327[232] = 0.0;
   out_8239720543617185327[233] = 0.0;
   out_8239720543617185327[234] = 0.0;
   out_8239720543617185327[235] = 0.0;
   out_8239720543617185327[236] = 0.0;
   out_8239720543617185327[237] = 0.0;
   out_8239720543617185327[238] = 0.0;
   out_8239720543617185327[239] = 0.0;
   out_8239720543617185327[240] = 0.0;
   out_8239720543617185327[241] = 0.0;
   out_8239720543617185327[242] = 0.0;
   out_8239720543617185327[243] = 0.0;
   out_8239720543617185327[244] = 0.0;
   out_8239720543617185327[245] = 0.0;
   out_8239720543617185327[246] = 0.0;
   out_8239720543617185327[247] = 1.0;
   out_8239720543617185327[248] = 0.0;
   out_8239720543617185327[249] = 0.0;
   out_8239720543617185327[250] = 0.0;
   out_8239720543617185327[251] = 0.0;
   out_8239720543617185327[252] = 0.0;
   out_8239720543617185327[253] = 0.0;
   out_8239720543617185327[254] = 0.0;
   out_8239720543617185327[255] = 0.0;
   out_8239720543617185327[256] = 0.0;
   out_8239720543617185327[257] = 0.0;
   out_8239720543617185327[258] = 0.0;
   out_8239720543617185327[259] = 0.0;
   out_8239720543617185327[260] = 0.0;
   out_8239720543617185327[261] = 0.0;
   out_8239720543617185327[262] = 0.0;
   out_8239720543617185327[263] = 0.0;
   out_8239720543617185327[264] = 0.0;
   out_8239720543617185327[265] = 0.0;
   out_8239720543617185327[266] = 1.0;
   out_8239720543617185327[267] = 0.0;
   out_8239720543617185327[268] = 0.0;
   out_8239720543617185327[269] = 0.0;
   out_8239720543617185327[270] = 0.0;
   out_8239720543617185327[271] = 0.0;
   out_8239720543617185327[272] = 0.0;
   out_8239720543617185327[273] = 0.0;
   out_8239720543617185327[274] = 0.0;
   out_8239720543617185327[275] = 0.0;
   out_8239720543617185327[276] = 0.0;
   out_8239720543617185327[277] = 0.0;
   out_8239720543617185327[278] = 0.0;
   out_8239720543617185327[279] = 0.0;
   out_8239720543617185327[280] = 0.0;
   out_8239720543617185327[281] = 0.0;
   out_8239720543617185327[282] = 0.0;
   out_8239720543617185327[283] = 0.0;
   out_8239720543617185327[284] = 0.0;
   out_8239720543617185327[285] = 1.0;
   out_8239720543617185327[286] = 0.0;
   out_8239720543617185327[287] = 0.0;
   out_8239720543617185327[288] = 0.0;
   out_8239720543617185327[289] = 0.0;
   out_8239720543617185327[290] = 0.0;
   out_8239720543617185327[291] = 0.0;
   out_8239720543617185327[292] = 0.0;
   out_8239720543617185327[293] = 0.0;
   out_8239720543617185327[294] = 0.0;
   out_8239720543617185327[295] = 0.0;
   out_8239720543617185327[296] = 0.0;
   out_8239720543617185327[297] = 0.0;
   out_8239720543617185327[298] = 0.0;
   out_8239720543617185327[299] = 0.0;
   out_8239720543617185327[300] = 0.0;
   out_8239720543617185327[301] = 0.0;
   out_8239720543617185327[302] = 0.0;
   out_8239720543617185327[303] = 0.0;
   out_8239720543617185327[304] = 1.0;
   out_8239720543617185327[305] = 0.0;
   out_8239720543617185327[306] = 0.0;
   out_8239720543617185327[307] = 0.0;
   out_8239720543617185327[308] = 0.0;
   out_8239720543617185327[309] = 0.0;
   out_8239720543617185327[310] = 0.0;
   out_8239720543617185327[311] = 0.0;
   out_8239720543617185327[312] = 0.0;
   out_8239720543617185327[313] = 0.0;
   out_8239720543617185327[314] = 0.0;
   out_8239720543617185327[315] = 0.0;
   out_8239720543617185327[316] = 0.0;
   out_8239720543617185327[317] = 0.0;
   out_8239720543617185327[318] = 0.0;
   out_8239720543617185327[319] = 0.0;
   out_8239720543617185327[320] = 0.0;
   out_8239720543617185327[321] = 0.0;
   out_8239720543617185327[322] = 0.0;
   out_8239720543617185327[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_8390985338154259917) {
   out_8390985338154259917[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_8390985338154259917[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_8390985338154259917[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_8390985338154259917[3] = dt*state[12] + state[3];
   out_8390985338154259917[4] = dt*state[13] + state[4];
   out_8390985338154259917[5] = dt*state[14] + state[5];
   out_8390985338154259917[6] = state[6];
   out_8390985338154259917[7] = state[7];
   out_8390985338154259917[8] = state[8];
   out_8390985338154259917[9] = state[9];
   out_8390985338154259917[10] = state[10];
   out_8390985338154259917[11] = state[11];
   out_8390985338154259917[12] = state[12];
   out_8390985338154259917[13] = state[13];
   out_8390985338154259917[14] = state[14];
   out_8390985338154259917[15] = state[15];
   out_8390985338154259917[16] = state[16];
   out_8390985338154259917[17] = state[17];
}
void F_fun(double *state, double dt, double *out_7387437751818787138) {
   out_7387437751818787138[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7387437751818787138[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7387437751818787138[2] = 0;
   out_7387437751818787138[3] = 0;
   out_7387437751818787138[4] = 0;
   out_7387437751818787138[5] = 0;
   out_7387437751818787138[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7387437751818787138[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7387437751818787138[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7387437751818787138[9] = 0;
   out_7387437751818787138[10] = 0;
   out_7387437751818787138[11] = 0;
   out_7387437751818787138[12] = 0;
   out_7387437751818787138[13] = 0;
   out_7387437751818787138[14] = 0;
   out_7387437751818787138[15] = 0;
   out_7387437751818787138[16] = 0;
   out_7387437751818787138[17] = 0;
   out_7387437751818787138[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7387437751818787138[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7387437751818787138[20] = 0;
   out_7387437751818787138[21] = 0;
   out_7387437751818787138[22] = 0;
   out_7387437751818787138[23] = 0;
   out_7387437751818787138[24] = 0;
   out_7387437751818787138[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7387437751818787138[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7387437751818787138[27] = 0;
   out_7387437751818787138[28] = 0;
   out_7387437751818787138[29] = 0;
   out_7387437751818787138[30] = 0;
   out_7387437751818787138[31] = 0;
   out_7387437751818787138[32] = 0;
   out_7387437751818787138[33] = 0;
   out_7387437751818787138[34] = 0;
   out_7387437751818787138[35] = 0;
   out_7387437751818787138[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7387437751818787138[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7387437751818787138[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7387437751818787138[39] = 0;
   out_7387437751818787138[40] = 0;
   out_7387437751818787138[41] = 0;
   out_7387437751818787138[42] = 0;
   out_7387437751818787138[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7387437751818787138[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7387437751818787138[45] = 0;
   out_7387437751818787138[46] = 0;
   out_7387437751818787138[47] = 0;
   out_7387437751818787138[48] = 0;
   out_7387437751818787138[49] = 0;
   out_7387437751818787138[50] = 0;
   out_7387437751818787138[51] = 0;
   out_7387437751818787138[52] = 0;
   out_7387437751818787138[53] = 0;
   out_7387437751818787138[54] = 0;
   out_7387437751818787138[55] = 0;
   out_7387437751818787138[56] = 0;
   out_7387437751818787138[57] = 1;
   out_7387437751818787138[58] = 0;
   out_7387437751818787138[59] = 0;
   out_7387437751818787138[60] = 0;
   out_7387437751818787138[61] = 0;
   out_7387437751818787138[62] = 0;
   out_7387437751818787138[63] = 0;
   out_7387437751818787138[64] = 0;
   out_7387437751818787138[65] = 0;
   out_7387437751818787138[66] = dt;
   out_7387437751818787138[67] = 0;
   out_7387437751818787138[68] = 0;
   out_7387437751818787138[69] = 0;
   out_7387437751818787138[70] = 0;
   out_7387437751818787138[71] = 0;
   out_7387437751818787138[72] = 0;
   out_7387437751818787138[73] = 0;
   out_7387437751818787138[74] = 0;
   out_7387437751818787138[75] = 0;
   out_7387437751818787138[76] = 1;
   out_7387437751818787138[77] = 0;
   out_7387437751818787138[78] = 0;
   out_7387437751818787138[79] = 0;
   out_7387437751818787138[80] = 0;
   out_7387437751818787138[81] = 0;
   out_7387437751818787138[82] = 0;
   out_7387437751818787138[83] = 0;
   out_7387437751818787138[84] = 0;
   out_7387437751818787138[85] = dt;
   out_7387437751818787138[86] = 0;
   out_7387437751818787138[87] = 0;
   out_7387437751818787138[88] = 0;
   out_7387437751818787138[89] = 0;
   out_7387437751818787138[90] = 0;
   out_7387437751818787138[91] = 0;
   out_7387437751818787138[92] = 0;
   out_7387437751818787138[93] = 0;
   out_7387437751818787138[94] = 0;
   out_7387437751818787138[95] = 1;
   out_7387437751818787138[96] = 0;
   out_7387437751818787138[97] = 0;
   out_7387437751818787138[98] = 0;
   out_7387437751818787138[99] = 0;
   out_7387437751818787138[100] = 0;
   out_7387437751818787138[101] = 0;
   out_7387437751818787138[102] = 0;
   out_7387437751818787138[103] = 0;
   out_7387437751818787138[104] = dt;
   out_7387437751818787138[105] = 0;
   out_7387437751818787138[106] = 0;
   out_7387437751818787138[107] = 0;
   out_7387437751818787138[108] = 0;
   out_7387437751818787138[109] = 0;
   out_7387437751818787138[110] = 0;
   out_7387437751818787138[111] = 0;
   out_7387437751818787138[112] = 0;
   out_7387437751818787138[113] = 0;
   out_7387437751818787138[114] = 1;
   out_7387437751818787138[115] = 0;
   out_7387437751818787138[116] = 0;
   out_7387437751818787138[117] = 0;
   out_7387437751818787138[118] = 0;
   out_7387437751818787138[119] = 0;
   out_7387437751818787138[120] = 0;
   out_7387437751818787138[121] = 0;
   out_7387437751818787138[122] = 0;
   out_7387437751818787138[123] = 0;
   out_7387437751818787138[124] = 0;
   out_7387437751818787138[125] = 0;
   out_7387437751818787138[126] = 0;
   out_7387437751818787138[127] = 0;
   out_7387437751818787138[128] = 0;
   out_7387437751818787138[129] = 0;
   out_7387437751818787138[130] = 0;
   out_7387437751818787138[131] = 0;
   out_7387437751818787138[132] = 0;
   out_7387437751818787138[133] = 1;
   out_7387437751818787138[134] = 0;
   out_7387437751818787138[135] = 0;
   out_7387437751818787138[136] = 0;
   out_7387437751818787138[137] = 0;
   out_7387437751818787138[138] = 0;
   out_7387437751818787138[139] = 0;
   out_7387437751818787138[140] = 0;
   out_7387437751818787138[141] = 0;
   out_7387437751818787138[142] = 0;
   out_7387437751818787138[143] = 0;
   out_7387437751818787138[144] = 0;
   out_7387437751818787138[145] = 0;
   out_7387437751818787138[146] = 0;
   out_7387437751818787138[147] = 0;
   out_7387437751818787138[148] = 0;
   out_7387437751818787138[149] = 0;
   out_7387437751818787138[150] = 0;
   out_7387437751818787138[151] = 0;
   out_7387437751818787138[152] = 1;
   out_7387437751818787138[153] = 0;
   out_7387437751818787138[154] = 0;
   out_7387437751818787138[155] = 0;
   out_7387437751818787138[156] = 0;
   out_7387437751818787138[157] = 0;
   out_7387437751818787138[158] = 0;
   out_7387437751818787138[159] = 0;
   out_7387437751818787138[160] = 0;
   out_7387437751818787138[161] = 0;
   out_7387437751818787138[162] = 0;
   out_7387437751818787138[163] = 0;
   out_7387437751818787138[164] = 0;
   out_7387437751818787138[165] = 0;
   out_7387437751818787138[166] = 0;
   out_7387437751818787138[167] = 0;
   out_7387437751818787138[168] = 0;
   out_7387437751818787138[169] = 0;
   out_7387437751818787138[170] = 0;
   out_7387437751818787138[171] = 1;
   out_7387437751818787138[172] = 0;
   out_7387437751818787138[173] = 0;
   out_7387437751818787138[174] = 0;
   out_7387437751818787138[175] = 0;
   out_7387437751818787138[176] = 0;
   out_7387437751818787138[177] = 0;
   out_7387437751818787138[178] = 0;
   out_7387437751818787138[179] = 0;
   out_7387437751818787138[180] = 0;
   out_7387437751818787138[181] = 0;
   out_7387437751818787138[182] = 0;
   out_7387437751818787138[183] = 0;
   out_7387437751818787138[184] = 0;
   out_7387437751818787138[185] = 0;
   out_7387437751818787138[186] = 0;
   out_7387437751818787138[187] = 0;
   out_7387437751818787138[188] = 0;
   out_7387437751818787138[189] = 0;
   out_7387437751818787138[190] = 1;
   out_7387437751818787138[191] = 0;
   out_7387437751818787138[192] = 0;
   out_7387437751818787138[193] = 0;
   out_7387437751818787138[194] = 0;
   out_7387437751818787138[195] = 0;
   out_7387437751818787138[196] = 0;
   out_7387437751818787138[197] = 0;
   out_7387437751818787138[198] = 0;
   out_7387437751818787138[199] = 0;
   out_7387437751818787138[200] = 0;
   out_7387437751818787138[201] = 0;
   out_7387437751818787138[202] = 0;
   out_7387437751818787138[203] = 0;
   out_7387437751818787138[204] = 0;
   out_7387437751818787138[205] = 0;
   out_7387437751818787138[206] = 0;
   out_7387437751818787138[207] = 0;
   out_7387437751818787138[208] = 0;
   out_7387437751818787138[209] = 1;
   out_7387437751818787138[210] = 0;
   out_7387437751818787138[211] = 0;
   out_7387437751818787138[212] = 0;
   out_7387437751818787138[213] = 0;
   out_7387437751818787138[214] = 0;
   out_7387437751818787138[215] = 0;
   out_7387437751818787138[216] = 0;
   out_7387437751818787138[217] = 0;
   out_7387437751818787138[218] = 0;
   out_7387437751818787138[219] = 0;
   out_7387437751818787138[220] = 0;
   out_7387437751818787138[221] = 0;
   out_7387437751818787138[222] = 0;
   out_7387437751818787138[223] = 0;
   out_7387437751818787138[224] = 0;
   out_7387437751818787138[225] = 0;
   out_7387437751818787138[226] = 0;
   out_7387437751818787138[227] = 0;
   out_7387437751818787138[228] = 1;
   out_7387437751818787138[229] = 0;
   out_7387437751818787138[230] = 0;
   out_7387437751818787138[231] = 0;
   out_7387437751818787138[232] = 0;
   out_7387437751818787138[233] = 0;
   out_7387437751818787138[234] = 0;
   out_7387437751818787138[235] = 0;
   out_7387437751818787138[236] = 0;
   out_7387437751818787138[237] = 0;
   out_7387437751818787138[238] = 0;
   out_7387437751818787138[239] = 0;
   out_7387437751818787138[240] = 0;
   out_7387437751818787138[241] = 0;
   out_7387437751818787138[242] = 0;
   out_7387437751818787138[243] = 0;
   out_7387437751818787138[244] = 0;
   out_7387437751818787138[245] = 0;
   out_7387437751818787138[246] = 0;
   out_7387437751818787138[247] = 1;
   out_7387437751818787138[248] = 0;
   out_7387437751818787138[249] = 0;
   out_7387437751818787138[250] = 0;
   out_7387437751818787138[251] = 0;
   out_7387437751818787138[252] = 0;
   out_7387437751818787138[253] = 0;
   out_7387437751818787138[254] = 0;
   out_7387437751818787138[255] = 0;
   out_7387437751818787138[256] = 0;
   out_7387437751818787138[257] = 0;
   out_7387437751818787138[258] = 0;
   out_7387437751818787138[259] = 0;
   out_7387437751818787138[260] = 0;
   out_7387437751818787138[261] = 0;
   out_7387437751818787138[262] = 0;
   out_7387437751818787138[263] = 0;
   out_7387437751818787138[264] = 0;
   out_7387437751818787138[265] = 0;
   out_7387437751818787138[266] = 1;
   out_7387437751818787138[267] = 0;
   out_7387437751818787138[268] = 0;
   out_7387437751818787138[269] = 0;
   out_7387437751818787138[270] = 0;
   out_7387437751818787138[271] = 0;
   out_7387437751818787138[272] = 0;
   out_7387437751818787138[273] = 0;
   out_7387437751818787138[274] = 0;
   out_7387437751818787138[275] = 0;
   out_7387437751818787138[276] = 0;
   out_7387437751818787138[277] = 0;
   out_7387437751818787138[278] = 0;
   out_7387437751818787138[279] = 0;
   out_7387437751818787138[280] = 0;
   out_7387437751818787138[281] = 0;
   out_7387437751818787138[282] = 0;
   out_7387437751818787138[283] = 0;
   out_7387437751818787138[284] = 0;
   out_7387437751818787138[285] = 1;
   out_7387437751818787138[286] = 0;
   out_7387437751818787138[287] = 0;
   out_7387437751818787138[288] = 0;
   out_7387437751818787138[289] = 0;
   out_7387437751818787138[290] = 0;
   out_7387437751818787138[291] = 0;
   out_7387437751818787138[292] = 0;
   out_7387437751818787138[293] = 0;
   out_7387437751818787138[294] = 0;
   out_7387437751818787138[295] = 0;
   out_7387437751818787138[296] = 0;
   out_7387437751818787138[297] = 0;
   out_7387437751818787138[298] = 0;
   out_7387437751818787138[299] = 0;
   out_7387437751818787138[300] = 0;
   out_7387437751818787138[301] = 0;
   out_7387437751818787138[302] = 0;
   out_7387437751818787138[303] = 0;
   out_7387437751818787138[304] = 1;
   out_7387437751818787138[305] = 0;
   out_7387437751818787138[306] = 0;
   out_7387437751818787138[307] = 0;
   out_7387437751818787138[308] = 0;
   out_7387437751818787138[309] = 0;
   out_7387437751818787138[310] = 0;
   out_7387437751818787138[311] = 0;
   out_7387437751818787138[312] = 0;
   out_7387437751818787138[313] = 0;
   out_7387437751818787138[314] = 0;
   out_7387437751818787138[315] = 0;
   out_7387437751818787138[316] = 0;
   out_7387437751818787138[317] = 0;
   out_7387437751818787138[318] = 0;
   out_7387437751818787138[319] = 0;
   out_7387437751818787138[320] = 0;
   out_7387437751818787138[321] = 0;
   out_7387437751818787138[322] = 0;
   out_7387437751818787138[323] = 1;
}
void h_4(double *state, double *unused, double *out_7944696164480074886) {
   out_7944696164480074886[0] = state[6] + state[9];
   out_7944696164480074886[1] = state[7] + state[10];
   out_7944696164480074886[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_5054505145053285554) {
   out_5054505145053285554[0] = 0;
   out_5054505145053285554[1] = 0;
   out_5054505145053285554[2] = 0;
   out_5054505145053285554[3] = 0;
   out_5054505145053285554[4] = 0;
   out_5054505145053285554[5] = 0;
   out_5054505145053285554[6] = 1;
   out_5054505145053285554[7] = 0;
   out_5054505145053285554[8] = 0;
   out_5054505145053285554[9] = 1;
   out_5054505145053285554[10] = 0;
   out_5054505145053285554[11] = 0;
   out_5054505145053285554[12] = 0;
   out_5054505145053285554[13] = 0;
   out_5054505145053285554[14] = 0;
   out_5054505145053285554[15] = 0;
   out_5054505145053285554[16] = 0;
   out_5054505145053285554[17] = 0;
   out_5054505145053285554[18] = 0;
   out_5054505145053285554[19] = 0;
   out_5054505145053285554[20] = 0;
   out_5054505145053285554[21] = 0;
   out_5054505145053285554[22] = 0;
   out_5054505145053285554[23] = 0;
   out_5054505145053285554[24] = 0;
   out_5054505145053285554[25] = 1;
   out_5054505145053285554[26] = 0;
   out_5054505145053285554[27] = 0;
   out_5054505145053285554[28] = 1;
   out_5054505145053285554[29] = 0;
   out_5054505145053285554[30] = 0;
   out_5054505145053285554[31] = 0;
   out_5054505145053285554[32] = 0;
   out_5054505145053285554[33] = 0;
   out_5054505145053285554[34] = 0;
   out_5054505145053285554[35] = 0;
   out_5054505145053285554[36] = 0;
   out_5054505145053285554[37] = 0;
   out_5054505145053285554[38] = 0;
   out_5054505145053285554[39] = 0;
   out_5054505145053285554[40] = 0;
   out_5054505145053285554[41] = 0;
   out_5054505145053285554[42] = 0;
   out_5054505145053285554[43] = 0;
   out_5054505145053285554[44] = 1;
   out_5054505145053285554[45] = 0;
   out_5054505145053285554[46] = 0;
   out_5054505145053285554[47] = 1;
   out_5054505145053285554[48] = 0;
   out_5054505145053285554[49] = 0;
   out_5054505145053285554[50] = 0;
   out_5054505145053285554[51] = 0;
   out_5054505145053285554[52] = 0;
   out_5054505145053285554[53] = 0;
}
void h_10(double *state, double *unused, double *out_8025046928071622883) {
   out_8025046928071622883[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_8025046928071622883[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_8025046928071622883[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_9058108717390451923) {
   out_9058108717390451923[0] = 0;
   out_9058108717390451923[1] = 9.8100000000000005*cos(state[1]);
   out_9058108717390451923[2] = 0;
   out_9058108717390451923[3] = 0;
   out_9058108717390451923[4] = -state[8];
   out_9058108717390451923[5] = state[7];
   out_9058108717390451923[6] = 0;
   out_9058108717390451923[7] = state[5];
   out_9058108717390451923[8] = -state[4];
   out_9058108717390451923[9] = 0;
   out_9058108717390451923[10] = 0;
   out_9058108717390451923[11] = 0;
   out_9058108717390451923[12] = 1;
   out_9058108717390451923[13] = 0;
   out_9058108717390451923[14] = 0;
   out_9058108717390451923[15] = 1;
   out_9058108717390451923[16] = 0;
   out_9058108717390451923[17] = 0;
   out_9058108717390451923[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_9058108717390451923[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_9058108717390451923[20] = 0;
   out_9058108717390451923[21] = state[8];
   out_9058108717390451923[22] = 0;
   out_9058108717390451923[23] = -state[6];
   out_9058108717390451923[24] = -state[5];
   out_9058108717390451923[25] = 0;
   out_9058108717390451923[26] = state[3];
   out_9058108717390451923[27] = 0;
   out_9058108717390451923[28] = 0;
   out_9058108717390451923[29] = 0;
   out_9058108717390451923[30] = 0;
   out_9058108717390451923[31] = 1;
   out_9058108717390451923[32] = 0;
   out_9058108717390451923[33] = 0;
   out_9058108717390451923[34] = 1;
   out_9058108717390451923[35] = 0;
   out_9058108717390451923[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_9058108717390451923[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_9058108717390451923[38] = 0;
   out_9058108717390451923[39] = -state[7];
   out_9058108717390451923[40] = state[6];
   out_9058108717390451923[41] = 0;
   out_9058108717390451923[42] = state[4];
   out_9058108717390451923[43] = -state[3];
   out_9058108717390451923[44] = 0;
   out_9058108717390451923[45] = 0;
   out_9058108717390451923[46] = 0;
   out_9058108717390451923[47] = 0;
   out_9058108717390451923[48] = 0;
   out_9058108717390451923[49] = 0;
   out_9058108717390451923[50] = 1;
   out_9058108717390451923[51] = 0;
   out_9058108717390451923[52] = 0;
   out_9058108717390451923[53] = 1;
}
void h_13(double *state, double *unused, double *out_5570002305261589877) {
   out_5570002305261589877[0] = state[3];
   out_5570002305261589877[1] = state[4];
   out_5570002305261589877[2] = state[5];
}
void H_13(double *state, double *unused, double *out_8888260608355809578) {
   out_8888260608355809578[0] = 0;
   out_8888260608355809578[1] = 0;
   out_8888260608355809578[2] = 0;
   out_8888260608355809578[3] = 1;
   out_8888260608355809578[4] = 0;
   out_8888260608355809578[5] = 0;
   out_8888260608355809578[6] = 0;
   out_8888260608355809578[7] = 0;
   out_8888260608355809578[8] = 0;
   out_8888260608355809578[9] = 0;
   out_8888260608355809578[10] = 0;
   out_8888260608355809578[11] = 0;
   out_8888260608355809578[12] = 0;
   out_8888260608355809578[13] = 0;
   out_8888260608355809578[14] = 0;
   out_8888260608355809578[15] = 0;
   out_8888260608355809578[16] = 0;
   out_8888260608355809578[17] = 0;
   out_8888260608355809578[18] = 0;
   out_8888260608355809578[19] = 0;
   out_8888260608355809578[20] = 0;
   out_8888260608355809578[21] = 0;
   out_8888260608355809578[22] = 1;
   out_8888260608355809578[23] = 0;
   out_8888260608355809578[24] = 0;
   out_8888260608355809578[25] = 0;
   out_8888260608355809578[26] = 0;
   out_8888260608355809578[27] = 0;
   out_8888260608355809578[28] = 0;
   out_8888260608355809578[29] = 0;
   out_8888260608355809578[30] = 0;
   out_8888260608355809578[31] = 0;
   out_8888260608355809578[32] = 0;
   out_8888260608355809578[33] = 0;
   out_8888260608355809578[34] = 0;
   out_8888260608355809578[35] = 0;
   out_8888260608355809578[36] = 0;
   out_8888260608355809578[37] = 0;
   out_8888260608355809578[38] = 0;
   out_8888260608355809578[39] = 0;
   out_8888260608355809578[40] = 0;
   out_8888260608355809578[41] = 1;
   out_8888260608355809578[42] = 0;
   out_8888260608355809578[43] = 0;
   out_8888260608355809578[44] = 0;
   out_8888260608355809578[45] = 0;
   out_8888260608355809578[46] = 0;
   out_8888260608355809578[47] = 0;
   out_8888260608355809578[48] = 0;
   out_8888260608355809578[49] = 0;
   out_8888260608355809578[50] = 0;
   out_8888260608355809578[51] = 0;
   out_8888260608355809578[52] = 0;
   out_8888260608355809578[53] = 0;
}
void h_14(double *state, double *unused, double *out_5496319211132217100) {
   out_5496319211132217100[0] = state[6];
   out_5496319211132217100[1] = state[7];
   out_5496319211132217100[2] = state[8];
}
void H_14(double *state, double *unused, double *out_8137293577348657850) {
   out_8137293577348657850[0] = 0;
   out_8137293577348657850[1] = 0;
   out_8137293577348657850[2] = 0;
   out_8137293577348657850[3] = 0;
   out_8137293577348657850[4] = 0;
   out_8137293577348657850[5] = 0;
   out_8137293577348657850[6] = 1;
   out_8137293577348657850[7] = 0;
   out_8137293577348657850[8] = 0;
   out_8137293577348657850[9] = 0;
   out_8137293577348657850[10] = 0;
   out_8137293577348657850[11] = 0;
   out_8137293577348657850[12] = 0;
   out_8137293577348657850[13] = 0;
   out_8137293577348657850[14] = 0;
   out_8137293577348657850[15] = 0;
   out_8137293577348657850[16] = 0;
   out_8137293577348657850[17] = 0;
   out_8137293577348657850[18] = 0;
   out_8137293577348657850[19] = 0;
   out_8137293577348657850[20] = 0;
   out_8137293577348657850[21] = 0;
   out_8137293577348657850[22] = 0;
   out_8137293577348657850[23] = 0;
   out_8137293577348657850[24] = 0;
   out_8137293577348657850[25] = 1;
   out_8137293577348657850[26] = 0;
   out_8137293577348657850[27] = 0;
   out_8137293577348657850[28] = 0;
   out_8137293577348657850[29] = 0;
   out_8137293577348657850[30] = 0;
   out_8137293577348657850[31] = 0;
   out_8137293577348657850[32] = 0;
   out_8137293577348657850[33] = 0;
   out_8137293577348657850[34] = 0;
   out_8137293577348657850[35] = 0;
   out_8137293577348657850[36] = 0;
   out_8137293577348657850[37] = 0;
   out_8137293577348657850[38] = 0;
   out_8137293577348657850[39] = 0;
   out_8137293577348657850[40] = 0;
   out_8137293577348657850[41] = 0;
   out_8137293577348657850[42] = 0;
   out_8137293577348657850[43] = 0;
   out_8137293577348657850[44] = 1;
   out_8137293577348657850[45] = 0;
   out_8137293577348657850[46] = 0;
   out_8137293577348657850[47] = 0;
   out_8137293577348657850[48] = 0;
   out_8137293577348657850[49] = 0;
   out_8137293577348657850[50] = 0;
   out_8137293577348657850[51] = 0;
   out_8137293577348657850[52] = 0;
   out_8137293577348657850[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_6572232961188805593) {
  err_fun(nom_x, delta_x, out_6572232961188805593);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_6961644705660497760) {
  inv_err_fun(nom_x, true_x, out_6961644705660497760);
}
void pose_H_mod_fun(double *state, double *out_8239720543617185327) {
  H_mod_fun(state, out_8239720543617185327);
}
void pose_f_fun(double *state, double dt, double *out_8390985338154259917) {
  f_fun(state,  dt, out_8390985338154259917);
}
void pose_F_fun(double *state, double dt, double *out_7387437751818787138) {
  F_fun(state,  dt, out_7387437751818787138);
}
void pose_h_4(double *state, double *unused, double *out_7944696164480074886) {
  h_4(state, unused, out_7944696164480074886);
}
void pose_H_4(double *state, double *unused, double *out_5054505145053285554) {
  H_4(state, unused, out_5054505145053285554);
}
void pose_h_10(double *state, double *unused, double *out_8025046928071622883) {
  h_10(state, unused, out_8025046928071622883);
}
void pose_H_10(double *state, double *unused, double *out_9058108717390451923) {
  H_10(state, unused, out_9058108717390451923);
}
void pose_h_13(double *state, double *unused, double *out_5570002305261589877) {
  h_13(state, unused, out_5570002305261589877);
}
void pose_H_13(double *state, double *unused, double *out_8888260608355809578) {
  H_13(state, unused, out_8888260608355809578);
}
void pose_h_14(double *state, double *unused, double *out_5496319211132217100) {
  h_14(state, unused, out_5496319211132217100);
}
void pose_H_14(double *state, double *unused, double *out_8137293577348657850) {
  H_14(state, unused, out_8137293577348657850);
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
