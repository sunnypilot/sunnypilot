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
void err_fun(double *nom_x, double *delta_x, double *out_563888458024996609) {
   out_563888458024996609[0] = delta_x[0] + nom_x[0];
   out_563888458024996609[1] = delta_x[1] + nom_x[1];
   out_563888458024996609[2] = delta_x[2] + nom_x[2];
   out_563888458024996609[3] = delta_x[3] + nom_x[3];
   out_563888458024996609[4] = delta_x[4] + nom_x[4];
   out_563888458024996609[5] = delta_x[5] + nom_x[5];
   out_563888458024996609[6] = delta_x[6] + nom_x[6];
   out_563888458024996609[7] = delta_x[7] + nom_x[7];
   out_563888458024996609[8] = delta_x[8] + nom_x[8];
   out_563888458024996609[9] = delta_x[9] + nom_x[9];
   out_563888458024996609[10] = delta_x[10] + nom_x[10];
   out_563888458024996609[11] = delta_x[11] + nom_x[11];
   out_563888458024996609[12] = delta_x[12] + nom_x[12];
   out_563888458024996609[13] = delta_x[13] + nom_x[13];
   out_563888458024996609[14] = delta_x[14] + nom_x[14];
   out_563888458024996609[15] = delta_x[15] + nom_x[15];
   out_563888458024996609[16] = delta_x[16] + nom_x[16];
   out_563888458024996609[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_2827031068694636390) {
   out_2827031068694636390[0] = -nom_x[0] + true_x[0];
   out_2827031068694636390[1] = -nom_x[1] + true_x[1];
   out_2827031068694636390[2] = -nom_x[2] + true_x[2];
   out_2827031068694636390[3] = -nom_x[3] + true_x[3];
   out_2827031068694636390[4] = -nom_x[4] + true_x[4];
   out_2827031068694636390[5] = -nom_x[5] + true_x[5];
   out_2827031068694636390[6] = -nom_x[6] + true_x[6];
   out_2827031068694636390[7] = -nom_x[7] + true_x[7];
   out_2827031068694636390[8] = -nom_x[8] + true_x[8];
   out_2827031068694636390[9] = -nom_x[9] + true_x[9];
   out_2827031068694636390[10] = -nom_x[10] + true_x[10];
   out_2827031068694636390[11] = -nom_x[11] + true_x[11];
   out_2827031068694636390[12] = -nom_x[12] + true_x[12];
   out_2827031068694636390[13] = -nom_x[13] + true_x[13];
   out_2827031068694636390[14] = -nom_x[14] + true_x[14];
   out_2827031068694636390[15] = -nom_x[15] + true_x[15];
   out_2827031068694636390[16] = -nom_x[16] + true_x[16];
   out_2827031068694636390[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_1263436547497383287) {
   out_1263436547497383287[0] = 1.0;
   out_1263436547497383287[1] = 0.0;
   out_1263436547497383287[2] = 0.0;
   out_1263436547497383287[3] = 0.0;
   out_1263436547497383287[4] = 0.0;
   out_1263436547497383287[5] = 0.0;
   out_1263436547497383287[6] = 0.0;
   out_1263436547497383287[7] = 0.0;
   out_1263436547497383287[8] = 0.0;
   out_1263436547497383287[9] = 0.0;
   out_1263436547497383287[10] = 0.0;
   out_1263436547497383287[11] = 0.0;
   out_1263436547497383287[12] = 0.0;
   out_1263436547497383287[13] = 0.0;
   out_1263436547497383287[14] = 0.0;
   out_1263436547497383287[15] = 0.0;
   out_1263436547497383287[16] = 0.0;
   out_1263436547497383287[17] = 0.0;
   out_1263436547497383287[18] = 0.0;
   out_1263436547497383287[19] = 1.0;
   out_1263436547497383287[20] = 0.0;
   out_1263436547497383287[21] = 0.0;
   out_1263436547497383287[22] = 0.0;
   out_1263436547497383287[23] = 0.0;
   out_1263436547497383287[24] = 0.0;
   out_1263436547497383287[25] = 0.0;
   out_1263436547497383287[26] = 0.0;
   out_1263436547497383287[27] = 0.0;
   out_1263436547497383287[28] = 0.0;
   out_1263436547497383287[29] = 0.0;
   out_1263436547497383287[30] = 0.0;
   out_1263436547497383287[31] = 0.0;
   out_1263436547497383287[32] = 0.0;
   out_1263436547497383287[33] = 0.0;
   out_1263436547497383287[34] = 0.0;
   out_1263436547497383287[35] = 0.0;
   out_1263436547497383287[36] = 0.0;
   out_1263436547497383287[37] = 0.0;
   out_1263436547497383287[38] = 1.0;
   out_1263436547497383287[39] = 0.0;
   out_1263436547497383287[40] = 0.0;
   out_1263436547497383287[41] = 0.0;
   out_1263436547497383287[42] = 0.0;
   out_1263436547497383287[43] = 0.0;
   out_1263436547497383287[44] = 0.0;
   out_1263436547497383287[45] = 0.0;
   out_1263436547497383287[46] = 0.0;
   out_1263436547497383287[47] = 0.0;
   out_1263436547497383287[48] = 0.0;
   out_1263436547497383287[49] = 0.0;
   out_1263436547497383287[50] = 0.0;
   out_1263436547497383287[51] = 0.0;
   out_1263436547497383287[52] = 0.0;
   out_1263436547497383287[53] = 0.0;
   out_1263436547497383287[54] = 0.0;
   out_1263436547497383287[55] = 0.0;
   out_1263436547497383287[56] = 0.0;
   out_1263436547497383287[57] = 1.0;
   out_1263436547497383287[58] = 0.0;
   out_1263436547497383287[59] = 0.0;
   out_1263436547497383287[60] = 0.0;
   out_1263436547497383287[61] = 0.0;
   out_1263436547497383287[62] = 0.0;
   out_1263436547497383287[63] = 0.0;
   out_1263436547497383287[64] = 0.0;
   out_1263436547497383287[65] = 0.0;
   out_1263436547497383287[66] = 0.0;
   out_1263436547497383287[67] = 0.0;
   out_1263436547497383287[68] = 0.0;
   out_1263436547497383287[69] = 0.0;
   out_1263436547497383287[70] = 0.0;
   out_1263436547497383287[71] = 0.0;
   out_1263436547497383287[72] = 0.0;
   out_1263436547497383287[73] = 0.0;
   out_1263436547497383287[74] = 0.0;
   out_1263436547497383287[75] = 0.0;
   out_1263436547497383287[76] = 1.0;
   out_1263436547497383287[77] = 0.0;
   out_1263436547497383287[78] = 0.0;
   out_1263436547497383287[79] = 0.0;
   out_1263436547497383287[80] = 0.0;
   out_1263436547497383287[81] = 0.0;
   out_1263436547497383287[82] = 0.0;
   out_1263436547497383287[83] = 0.0;
   out_1263436547497383287[84] = 0.0;
   out_1263436547497383287[85] = 0.0;
   out_1263436547497383287[86] = 0.0;
   out_1263436547497383287[87] = 0.0;
   out_1263436547497383287[88] = 0.0;
   out_1263436547497383287[89] = 0.0;
   out_1263436547497383287[90] = 0.0;
   out_1263436547497383287[91] = 0.0;
   out_1263436547497383287[92] = 0.0;
   out_1263436547497383287[93] = 0.0;
   out_1263436547497383287[94] = 0.0;
   out_1263436547497383287[95] = 1.0;
   out_1263436547497383287[96] = 0.0;
   out_1263436547497383287[97] = 0.0;
   out_1263436547497383287[98] = 0.0;
   out_1263436547497383287[99] = 0.0;
   out_1263436547497383287[100] = 0.0;
   out_1263436547497383287[101] = 0.0;
   out_1263436547497383287[102] = 0.0;
   out_1263436547497383287[103] = 0.0;
   out_1263436547497383287[104] = 0.0;
   out_1263436547497383287[105] = 0.0;
   out_1263436547497383287[106] = 0.0;
   out_1263436547497383287[107] = 0.0;
   out_1263436547497383287[108] = 0.0;
   out_1263436547497383287[109] = 0.0;
   out_1263436547497383287[110] = 0.0;
   out_1263436547497383287[111] = 0.0;
   out_1263436547497383287[112] = 0.0;
   out_1263436547497383287[113] = 0.0;
   out_1263436547497383287[114] = 1.0;
   out_1263436547497383287[115] = 0.0;
   out_1263436547497383287[116] = 0.0;
   out_1263436547497383287[117] = 0.0;
   out_1263436547497383287[118] = 0.0;
   out_1263436547497383287[119] = 0.0;
   out_1263436547497383287[120] = 0.0;
   out_1263436547497383287[121] = 0.0;
   out_1263436547497383287[122] = 0.0;
   out_1263436547497383287[123] = 0.0;
   out_1263436547497383287[124] = 0.0;
   out_1263436547497383287[125] = 0.0;
   out_1263436547497383287[126] = 0.0;
   out_1263436547497383287[127] = 0.0;
   out_1263436547497383287[128] = 0.0;
   out_1263436547497383287[129] = 0.0;
   out_1263436547497383287[130] = 0.0;
   out_1263436547497383287[131] = 0.0;
   out_1263436547497383287[132] = 0.0;
   out_1263436547497383287[133] = 1.0;
   out_1263436547497383287[134] = 0.0;
   out_1263436547497383287[135] = 0.0;
   out_1263436547497383287[136] = 0.0;
   out_1263436547497383287[137] = 0.0;
   out_1263436547497383287[138] = 0.0;
   out_1263436547497383287[139] = 0.0;
   out_1263436547497383287[140] = 0.0;
   out_1263436547497383287[141] = 0.0;
   out_1263436547497383287[142] = 0.0;
   out_1263436547497383287[143] = 0.0;
   out_1263436547497383287[144] = 0.0;
   out_1263436547497383287[145] = 0.0;
   out_1263436547497383287[146] = 0.0;
   out_1263436547497383287[147] = 0.0;
   out_1263436547497383287[148] = 0.0;
   out_1263436547497383287[149] = 0.0;
   out_1263436547497383287[150] = 0.0;
   out_1263436547497383287[151] = 0.0;
   out_1263436547497383287[152] = 1.0;
   out_1263436547497383287[153] = 0.0;
   out_1263436547497383287[154] = 0.0;
   out_1263436547497383287[155] = 0.0;
   out_1263436547497383287[156] = 0.0;
   out_1263436547497383287[157] = 0.0;
   out_1263436547497383287[158] = 0.0;
   out_1263436547497383287[159] = 0.0;
   out_1263436547497383287[160] = 0.0;
   out_1263436547497383287[161] = 0.0;
   out_1263436547497383287[162] = 0.0;
   out_1263436547497383287[163] = 0.0;
   out_1263436547497383287[164] = 0.0;
   out_1263436547497383287[165] = 0.0;
   out_1263436547497383287[166] = 0.0;
   out_1263436547497383287[167] = 0.0;
   out_1263436547497383287[168] = 0.0;
   out_1263436547497383287[169] = 0.0;
   out_1263436547497383287[170] = 0.0;
   out_1263436547497383287[171] = 1.0;
   out_1263436547497383287[172] = 0.0;
   out_1263436547497383287[173] = 0.0;
   out_1263436547497383287[174] = 0.0;
   out_1263436547497383287[175] = 0.0;
   out_1263436547497383287[176] = 0.0;
   out_1263436547497383287[177] = 0.0;
   out_1263436547497383287[178] = 0.0;
   out_1263436547497383287[179] = 0.0;
   out_1263436547497383287[180] = 0.0;
   out_1263436547497383287[181] = 0.0;
   out_1263436547497383287[182] = 0.0;
   out_1263436547497383287[183] = 0.0;
   out_1263436547497383287[184] = 0.0;
   out_1263436547497383287[185] = 0.0;
   out_1263436547497383287[186] = 0.0;
   out_1263436547497383287[187] = 0.0;
   out_1263436547497383287[188] = 0.0;
   out_1263436547497383287[189] = 0.0;
   out_1263436547497383287[190] = 1.0;
   out_1263436547497383287[191] = 0.0;
   out_1263436547497383287[192] = 0.0;
   out_1263436547497383287[193] = 0.0;
   out_1263436547497383287[194] = 0.0;
   out_1263436547497383287[195] = 0.0;
   out_1263436547497383287[196] = 0.0;
   out_1263436547497383287[197] = 0.0;
   out_1263436547497383287[198] = 0.0;
   out_1263436547497383287[199] = 0.0;
   out_1263436547497383287[200] = 0.0;
   out_1263436547497383287[201] = 0.0;
   out_1263436547497383287[202] = 0.0;
   out_1263436547497383287[203] = 0.0;
   out_1263436547497383287[204] = 0.0;
   out_1263436547497383287[205] = 0.0;
   out_1263436547497383287[206] = 0.0;
   out_1263436547497383287[207] = 0.0;
   out_1263436547497383287[208] = 0.0;
   out_1263436547497383287[209] = 1.0;
   out_1263436547497383287[210] = 0.0;
   out_1263436547497383287[211] = 0.0;
   out_1263436547497383287[212] = 0.0;
   out_1263436547497383287[213] = 0.0;
   out_1263436547497383287[214] = 0.0;
   out_1263436547497383287[215] = 0.0;
   out_1263436547497383287[216] = 0.0;
   out_1263436547497383287[217] = 0.0;
   out_1263436547497383287[218] = 0.0;
   out_1263436547497383287[219] = 0.0;
   out_1263436547497383287[220] = 0.0;
   out_1263436547497383287[221] = 0.0;
   out_1263436547497383287[222] = 0.0;
   out_1263436547497383287[223] = 0.0;
   out_1263436547497383287[224] = 0.0;
   out_1263436547497383287[225] = 0.0;
   out_1263436547497383287[226] = 0.0;
   out_1263436547497383287[227] = 0.0;
   out_1263436547497383287[228] = 1.0;
   out_1263436547497383287[229] = 0.0;
   out_1263436547497383287[230] = 0.0;
   out_1263436547497383287[231] = 0.0;
   out_1263436547497383287[232] = 0.0;
   out_1263436547497383287[233] = 0.0;
   out_1263436547497383287[234] = 0.0;
   out_1263436547497383287[235] = 0.0;
   out_1263436547497383287[236] = 0.0;
   out_1263436547497383287[237] = 0.0;
   out_1263436547497383287[238] = 0.0;
   out_1263436547497383287[239] = 0.0;
   out_1263436547497383287[240] = 0.0;
   out_1263436547497383287[241] = 0.0;
   out_1263436547497383287[242] = 0.0;
   out_1263436547497383287[243] = 0.0;
   out_1263436547497383287[244] = 0.0;
   out_1263436547497383287[245] = 0.0;
   out_1263436547497383287[246] = 0.0;
   out_1263436547497383287[247] = 1.0;
   out_1263436547497383287[248] = 0.0;
   out_1263436547497383287[249] = 0.0;
   out_1263436547497383287[250] = 0.0;
   out_1263436547497383287[251] = 0.0;
   out_1263436547497383287[252] = 0.0;
   out_1263436547497383287[253] = 0.0;
   out_1263436547497383287[254] = 0.0;
   out_1263436547497383287[255] = 0.0;
   out_1263436547497383287[256] = 0.0;
   out_1263436547497383287[257] = 0.0;
   out_1263436547497383287[258] = 0.0;
   out_1263436547497383287[259] = 0.0;
   out_1263436547497383287[260] = 0.0;
   out_1263436547497383287[261] = 0.0;
   out_1263436547497383287[262] = 0.0;
   out_1263436547497383287[263] = 0.0;
   out_1263436547497383287[264] = 0.0;
   out_1263436547497383287[265] = 0.0;
   out_1263436547497383287[266] = 1.0;
   out_1263436547497383287[267] = 0.0;
   out_1263436547497383287[268] = 0.0;
   out_1263436547497383287[269] = 0.0;
   out_1263436547497383287[270] = 0.0;
   out_1263436547497383287[271] = 0.0;
   out_1263436547497383287[272] = 0.0;
   out_1263436547497383287[273] = 0.0;
   out_1263436547497383287[274] = 0.0;
   out_1263436547497383287[275] = 0.0;
   out_1263436547497383287[276] = 0.0;
   out_1263436547497383287[277] = 0.0;
   out_1263436547497383287[278] = 0.0;
   out_1263436547497383287[279] = 0.0;
   out_1263436547497383287[280] = 0.0;
   out_1263436547497383287[281] = 0.0;
   out_1263436547497383287[282] = 0.0;
   out_1263436547497383287[283] = 0.0;
   out_1263436547497383287[284] = 0.0;
   out_1263436547497383287[285] = 1.0;
   out_1263436547497383287[286] = 0.0;
   out_1263436547497383287[287] = 0.0;
   out_1263436547497383287[288] = 0.0;
   out_1263436547497383287[289] = 0.0;
   out_1263436547497383287[290] = 0.0;
   out_1263436547497383287[291] = 0.0;
   out_1263436547497383287[292] = 0.0;
   out_1263436547497383287[293] = 0.0;
   out_1263436547497383287[294] = 0.0;
   out_1263436547497383287[295] = 0.0;
   out_1263436547497383287[296] = 0.0;
   out_1263436547497383287[297] = 0.0;
   out_1263436547497383287[298] = 0.0;
   out_1263436547497383287[299] = 0.0;
   out_1263436547497383287[300] = 0.0;
   out_1263436547497383287[301] = 0.0;
   out_1263436547497383287[302] = 0.0;
   out_1263436547497383287[303] = 0.0;
   out_1263436547497383287[304] = 1.0;
   out_1263436547497383287[305] = 0.0;
   out_1263436547497383287[306] = 0.0;
   out_1263436547497383287[307] = 0.0;
   out_1263436547497383287[308] = 0.0;
   out_1263436547497383287[309] = 0.0;
   out_1263436547497383287[310] = 0.0;
   out_1263436547497383287[311] = 0.0;
   out_1263436547497383287[312] = 0.0;
   out_1263436547497383287[313] = 0.0;
   out_1263436547497383287[314] = 0.0;
   out_1263436547497383287[315] = 0.0;
   out_1263436547497383287[316] = 0.0;
   out_1263436547497383287[317] = 0.0;
   out_1263436547497383287[318] = 0.0;
   out_1263436547497383287[319] = 0.0;
   out_1263436547497383287[320] = 0.0;
   out_1263436547497383287[321] = 0.0;
   out_1263436547497383287[322] = 0.0;
   out_1263436547497383287[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_4109988172822782757) {
   out_4109988172822782757[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_4109988172822782757[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_4109988172822782757[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_4109988172822782757[3] = dt*state[12] + state[3];
   out_4109988172822782757[4] = dt*state[13] + state[4];
   out_4109988172822782757[5] = dt*state[14] + state[5];
   out_4109988172822782757[6] = state[6];
   out_4109988172822782757[7] = state[7];
   out_4109988172822782757[8] = state[8];
   out_4109988172822782757[9] = state[9];
   out_4109988172822782757[10] = state[10];
   out_4109988172822782757[11] = state[11];
   out_4109988172822782757[12] = state[12];
   out_4109988172822782757[13] = state[13];
   out_4109988172822782757[14] = state[14];
   out_4109988172822782757[15] = state[15];
   out_4109988172822782757[16] = state[16];
   out_4109988172822782757[17] = state[17];
}
void F_fun(double *state, double dt, double *out_1638847560690775657) {
   out_1638847560690775657[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1638847560690775657[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1638847560690775657[2] = 0;
   out_1638847560690775657[3] = 0;
   out_1638847560690775657[4] = 0;
   out_1638847560690775657[5] = 0;
   out_1638847560690775657[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1638847560690775657[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1638847560690775657[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1638847560690775657[9] = 0;
   out_1638847560690775657[10] = 0;
   out_1638847560690775657[11] = 0;
   out_1638847560690775657[12] = 0;
   out_1638847560690775657[13] = 0;
   out_1638847560690775657[14] = 0;
   out_1638847560690775657[15] = 0;
   out_1638847560690775657[16] = 0;
   out_1638847560690775657[17] = 0;
   out_1638847560690775657[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1638847560690775657[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1638847560690775657[20] = 0;
   out_1638847560690775657[21] = 0;
   out_1638847560690775657[22] = 0;
   out_1638847560690775657[23] = 0;
   out_1638847560690775657[24] = 0;
   out_1638847560690775657[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1638847560690775657[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1638847560690775657[27] = 0;
   out_1638847560690775657[28] = 0;
   out_1638847560690775657[29] = 0;
   out_1638847560690775657[30] = 0;
   out_1638847560690775657[31] = 0;
   out_1638847560690775657[32] = 0;
   out_1638847560690775657[33] = 0;
   out_1638847560690775657[34] = 0;
   out_1638847560690775657[35] = 0;
   out_1638847560690775657[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1638847560690775657[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1638847560690775657[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1638847560690775657[39] = 0;
   out_1638847560690775657[40] = 0;
   out_1638847560690775657[41] = 0;
   out_1638847560690775657[42] = 0;
   out_1638847560690775657[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1638847560690775657[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1638847560690775657[45] = 0;
   out_1638847560690775657[46] = 0;
   out_1638847560690775657[47] = 0;
   out_1638847560690775657[48] = 0;
   out_1638847560690775657[49] = 0;
   out_1638847560690775657[50] = 0;
   out_1638847560690775657[51] = 0;
   out_1638847560690775657[52] = 0;
   out_1638847560690775657[53] = 0;
   out_1638847560690775657[54] = 0;
   out_1638847560690775657[55] = 0;
   out_1638847560690775657[56] = 0;
   out_1638847560690775657[57] = 1;
   out_1638847560690775657[58] = 0;
   out_1638847560690775657[59] = 0;
   out_1638847560690775657[60] = 0;
   out_1638847560690775657[61] = 0;
   out_1638847560690775657[62] = 0;
   out_1638847560690775657[63] = 0;
   out_1638847560690775657[64] = 0;
   out_1638847560690775657[65] = 0;
   out_1638847560690775657[66] = dt;
   out_1638847560690775657[67] = 0;
   out_1638847560690775657[68] = 0;
   out_1638847560690775657[69] = 0;
   out_1638847560690775657[70] = 0;
   out_1638847560690775657[71] = 0;
   out_1638847560690775657[72] = 0;
   out_1638847560690775657[73] = 0;
   out_1638847560690775657[74] = 0;
   out_1638847560690775657[75] = 0;
   out_1638847560690775657[76] = 1;
   out_1638847560690775657[77] = 0;
   out_1638847560690775657[78] = 0;
   out_1638847560690775657[79] = 0;
   out_1638847560690775657[80] = 0;
   out_1638847560690775657[81] = 0;
   out_1638847560690775657[82] = 0;
   out_1638847560690775657[83] = 0;
   out_1638847560690775657[84] = 0;
   out_1638847560690775657[85] = dt;
   out_1638847560690775657[86] = 0;
   out_1638847560690775657[87] = 0;
   out_1638847560690775657[88] = 0;
   out_1638847560690775657[89] = 0;
   out_1638847560690775657[90] = 0;
   out_1638847560690775657[91] = 0;
   out_1638847560690775657[92] = 0;
   out_1638847560690775657[93] = 0;
   out_1638847560690775657[94] = 0;
   out_1638847560690775657[95] = 1;
   out_1638847560690775657[96] = 0;
   out_1638847560690775657[97] = 0;
   out_1638847560690775657[98] = 0;
   out_1638847560690775657[99] = 0;
   out_1638847560690775657[100] = 0;
   out_1638847560690775657[101] = 0;
   out_1638847560690775657[102] = 0;
   out_1638847560690775657[103] = 0;
   out_1638847560690775657[104] = dt;
   out_1638847560690775657[105] = 0;
   out_1638847560690775657[106] = 0;
   out_1638847560690775657[107] = 0;
   out_1638847560690775657[108] = 0;
   out_1638847560690775657[109] = 0;
   out_1638847560690775657[110] = 0;
   out_1638847560690775657[111] = 0;
   out_1638847560690775657[112] = 0;
   out_1638847560690775657[113] = 0;
   out_1638847560690775657[114] = 1;
   out_1638847560690775657[115] = 0;
   out_1638847560690775657[116] = 0;
   out_1638847560690775657[117] = 0;
   out_1638847560690775657[118] = 0;
   out_1638847560690775657[119] = 0;
   out_1638847560690775657[120] = 0;
   out_1638847560690775657[121] = 0;
   out_1638847560690775657[122] = 0;
   out_1638847560690775657[123] = 0;
   out_1638847560690775657[124] = 0;
   out_1638847560690775657[125] = 0;
   out_1638847560690775657[126] = 0;
   out_1638847560690775657[127] = 0;
   out_1638847560690775657[128] = 0;
   out_1638847560690775657[129] = 0;
   out_1638847560690775657[130] = 0;
   out_1638847560690775657[131] = 0;
   out_1638847560690775657[132] = 0;
   out_1638847560690775657[133] = 1;
   out_1638847560690775657[134] = 0;
   out_1638847560690775657[135] = 0;
   out_1638847560690775657[136] = 0;
   out_1638847560690775657[137] = 0;
   out_1638847560690775657[138] = 0;
   out_1638847560690775657[139] = 0;
   out_1638847560690775657[140] = 0;
   out_1638847560690775657[141] = 0;
   out_1638847560690775657[142] = 0;
   out_1638847560690775657[143] = 0;
   out_1638847560690775657[144] = 0;
   out_1638847560690775657[145] = 0;
   out_1638847560690775657[146] = 0;
   out_1638847560690775657[147] = 0;
   out_1638847560690775657[148] = 0;
   out_1638847560690775657[149] = 0;
   out_1638847560690775657[150] = 0;
   out_1638847560690775657[151] = 0;
   out_1638847560690775657[152] = 1;
   out_1638847560690775657[153] = 0;
   out_1638847560690775657[154] = 0;
   out_1638847560690775657[155] = 0;
   out_1638847560690775657[156] = 0;
   out_1638847560690775657[157] = 0;
   out_1638847560690775657[158] = 0;
   out_1638847560690775657[159] = 0;
   out_1638847560690775657[160] = 0;
   out_1638847560690775657[161] = 0;
   out_1638847560690775657[162] = 0;
   out_1638847560690775657[163] = 0;
   out_1638847560690775657[164] = 0;
   out_1638847560690775657[165] = 0;
   out_1638847560690775657[166] = 0;
   out_1638847560690775657[167] = 0;
   out_1638847560690775657[168] = 0;
   out_1638847560690775657[169] = 0;
   out_1638847560690775657[170] = 0;
   out_1638847560690775657[171] = 1;
   out_1638847560690775657[172] = 0;
   out_1638847560690775657[173] = 0;
   out_1638847560690775657[174] = 0;
   out_1638847560690775657[175] = 0;
   out_1638847560690775657[176] = 0;
   out_1638847560690775657[177] = 0;
   out_1638847560690775657[178] = 0;
   out_1638847560690775657[179] = 0;
   out_1638847560690775657[180] = 0;
   out_1638847560690775657[181] = 0;
   out_1638847560690775657[182] = 0;
   out_1638847560690775657[183] = 0;
   out_1638847560690775657[184] = 0;
   out_1638847560690775657[185] = 0;
   out_1638847560690775657[186] = 0;
   out_1638847560690775657[187] = 0;
   out_1638847560690775657[188] = 0;
   out_1638847560690775657[189] = 0;
   out_1638847560690775657[190] = 1;
   out_1638847560690775657[191] = 0;
   out_1638847560690775657[192] = 0;
   out_1638847560690775657[193] = 0;
   out_1638847560690775657[194] = 0;
   out_1638847560690775657[195] = 0;
   out_1638847560690775657[196] = 0;
   out_1638847560690775657[197] = 0;
   out_1638847560690775657[198] = 0;
   out_1638847560690775657[199] = 0;
   out_1638847560690775657[200] = 0;
   out_1638847560690775657[201] = 0;
   out_1638847560690775657[202] = 0;
   out_1638847560690775657[203] = 0;
   out_1638847560690775657[204] = 0;
   out_1638847560690775657[205] = 0;
   out_1638847560690775657[206] = 0;
   out_1638847560690775657[207] = 0;
   out_1638847560690775657[208] = 0;
   out_1638847560690775657[209] = 1;
   out_1638847560690775657[210] = 0;
   out_1638847560690775657[211] = 0;
   out_1638847560690775657[212] = 0;
   out_1638847560690775657[213] = 0;
   out_1638847560690775657[214] = 0;
   out_1638847560690775657[215] = 0;
   out_1638847560690775657[216] = 0;
   out_1638847560690775657[217] = 0;
   out_1638847560690775657[218] = 0;
   out_1638847560690775657[219] = 0;
   out_1638847560690775657[220] = 0;
   out_1638847560690775657[221] = 0;
   out_1638847560690775657[222] = 0;
   out_1638847560690775657[223] = 0;
   out_1638847560690775657[224] = 0;
   out_1638847560690775657[225] = 0;
   out_1638847560690775657[226] = 0;
   out_1638847560690775657[227] = 0;
   out_1638847560690775657[228] = 1;
   out_1638847560690775657[229] = 0;
   out_1638847560690775657[230] = 0;
   out_1638847560690775657[231] = 0;
   out_1638847560690775657[232] = 0;
   out_1638847560690775657[233] = 0;
   out_1638847560690775657[234] = 0;
   out_1638847560690775657[235] = 0;
   out_1638847560690775657[236] = 0;
   out_1638847560690775657[237] = 0;
   out_1638847560690775657[238] = 0;
   out_1638847560690775657[239] = 0;
   out_1638847560690775657[240] = 0;
   out_1638847560690775657[241] = 0;
   out_1638847560690775657[242] = 0;
   out_1638847560690775657[243] = 0;
   out_1638847560690775657[244] = 0;
   out_1638847560690775657[245] = 0;
   out_1638847560690775657[246] = 0;
   out_1638847560690775657[247] = 1;
   out_1638847560690775657[248] = 0;
   out_1638847560690775657[249] = 0;
   out_1638847560690775657[250] = 0;
   out_1638847560690775657[251] = 0;
   out_1638847560690775657[252] = 0;
   out_1638847560690775657[253] = 0;
   out_1638847560690775657[254] = 0;
   out_1638847560690775657[255] = 0;
   out_1638847560690775657[256] = 0;
   out_1638847560690775657[257] = 0;
   out_1638847560690775657[258] = 0;
   out_1638847560690775657[259] = 0;
   out_1638847560690775657[260] = 0;
   out_1638847560690775657[261] = 0;
   out_1638847560690775657[262] = 0;
   out_1638847560690775657[263] = 0;
   out_1638847560690775657[264] = 0;
   out_1638847560690775657[265] = 0;
   out_1638847560690775657[266] = 1;
   out_1638847560690775657[267] = 0;
   out_1638847560690775657[268] = 0;
   out_1638847560690775657[269] = 0;
   out_1638847560690775657[270] = 0;
   out_1638847560690775657[271] = 0;
   out_1638847560690775657[272] = 0;
   out_1638847560690775657[273] = 0;
   out_1638847560690775657[274] = 0;
   out_1638847560690775657[275] = 0;
   out_1638847560690775657[276] = 0;
   out_1638847560690775657[277] = 0;
   out_1638847560690775657[278] = 0;
   out_1638847560690775657[279] = 0;
   out_1638847560690775657[280] = 0;
   out_1638847560690775657[281] = 0;
   out_1638847560690775657[282] = 0;
   out_1638847560690775657[283] = 0;
   out_1638847560690775657[284] = 0;
   out_1638847560690775657[285] = 1;
   out_1638847560690775657[286] = 0;
   out_1638847560690775657[287] = 0;
   out_1638847560690775657[288] = 0;
   out_1638847560690775657[289] = 0;
   out_1638847560690775657[290] = 0;
   out_1638847560690775657[291] = 0;
   out_1638847560690775657[292] = 0;
   out_1638847560690775657[293] = 0;
   out_1638847560690775657[294] = 0;
   out_1638847560690775657[295] = 0;
   out_1638847560690775657[296] = 0;
   out_1638847560690775657[297] = 0;
   out_1638847560690775657[298] = 0;
   out_1638847560690775657[299] = 0;
   out_1638847560690775657[300] = 0;
   out_1638847560690775657[301] = 0;
   out_1638847560690775657[302] = 0;
   out_1638847560690775657[303] = 0;
   out_1638847560690775657[304] = 1;
   out_1638847560690775657[305] = 0;
   out_1638847560690775657[306] = 0;
   out_1638847560690775657[307] = 0;
   out_1638847560690775657[308] = 0;
   out_1638847560690775657[309] = 0;
   out_1638847560690775657[310] = 0;
   out_1638847560690775657[311] = 0;
   out_1638847560690775657[312] = 0;
   out_1638847560690775657[313] = 0;
   out_1638847560690775657[314] = 0;
   out_1638847560690775657[315] = 0;
   out_1638847560690775657[316] = 0;
   out_1638847560690775657[317] = 0;
   out_1638847560690775657[318] = 0;
   out_1638847560690775657[319] = 0;
   out_1638847560690775657[320] = 0;
   out_1638847560690775657[321] = 0;
   out_1638847560690775657[322] = 0;
   out_1638847560690775657[323] = 1;
}
void h_4(double *state, double *unused, double *out_3140546782986528373) {
   out_3140546782986528373[0] = state[6] + state[9];
   out_3140546782986528373[1] = state[7] + state[10];
   out_3140546782986528373[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_5665086132193337519) {
   out_5665086132193337519[0] = 0;
   out_5665086132193337519[1] = 0;
   out_5665086132193337519[2] = 0;
   out_5665086132193337519[3] = 0;
   out_5665086132193337519[4] = 0;
   out_5665086132193337519[5] = 0;
   out_5665086132193337519[6] = 1;
   out_5665086132193337519[7] = 0;
   out_5665086132193337519[8] = 0;
   out_5665086132193337519[9] = 1;
   out_5665086132193337519[10] = 0;
   out_5665086132193337519[11] = 0;
   out_5665086132193337519[12] = 0;
   out_5665086132193337519[13] = 0;
   out_5665086132193337519[14] = 0;
   out_5665086132193337519[15] = 0;
   out_5665086132193337519[16] = 0;
   out_5665086132193337519[17] = 0;
   out_5665086132193337519[18] = 0;
   out_5665086132193337519[19] = 0;
   out_5665086132193337519[20] = 0;
   out_5665086132193337519[21] = 0;
   out_5665086132193337519[22] = 0;
   out_5665086132193337519[23] = 0;
   out_5665086132193337519[24] = 0;
   out_5665086132193337519[25] = 1;
   out_5665086132193337519[26] = 0;
   out_5665086132193337519[27] = 0;
   out_5665086132193337519[28] = 1;
   out_5665086132193337519[29] = 0;
   out_5665086132193337519[30] = 0;
   out_5665086132193337519[31] = 0;
   out_5665086132193337519[32] = 0;
   out_5665086132193337519[33] = 0;
   out_5665086132193337519[34] = 0;
   out_5665086132193337519[35] = 0;
   out_5665086132193337519[36] = 0;
   out_5665086132193337519[37] = 0;
   out_5665086132193337519[38] = 0;
   out_5665086132193337519[39] = 0;
   out_5665086132193337519[40] = 0;
   out_5665086132193337519[41] = 0;
   out_5665086132193337519[42] = 0;
   out_5665086132193337519[43] = 0;
   out_5665086132193337519[44] = 1;
   out_5665086132193337519[45] = 0;
   out_5665086132193337519[46] = 0;
   out_5665086132193337519[47] = 1;
   out_5665086132193337519[48] = 0;
   out_5665086132193337519[49] = 0;
   out_5665086132193337519[50] = 0;
   out_5665086132193337519[51] = 0;
   out_5665086132193337519[52] = 0;
   out_5665086132193337519[53] = 0;
}
void h_10(double *state, double *unused, double *out_1047681176706420091) {
   out_1047681176706420091[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_1047681176706420091[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_1047681176706420091[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_7033670843842498835) {
   out_7033670843842498835[0] = 0;
   out_7033670843842498835[1] = 9.8100000000000005*cos(state[1]);
   out_7033670843842498835[2] = 0;
   out_7033670843842498835[3] = 0;
   out_7033670843842498835[4] = -state[8];
   out_7033670843842498835[5] = state[7];
   out_7033670843842498835[6] = 0;
   out_7033670843842498835[7] = state[5];
   out_7033670843842498835[8] = -state[4];
   out_7033670843842498835[9] = 0;
   out_7033670843842498835[10] = 0;
   out_7033670843842498835[11] = 0;
   out_7033670843842498835[12] = 1;
   out_7033670843842498835[13] = 0;
   out_7033670843842498835[14] = 0;
   out_7033670843842498835[15] = 1;
   out_7033670843842498835[16] = 0;
   out_7033670843842498835[17] = 0;
   out_7033670843842498835[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_7033670843842498835[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_7033670843842498835[20] = 0;
   out_7033670843842498835[21] = state[8];
   out_7033670843842498835[22] = 0;
   out_7033670843842498835[23] = -state[6];
   out_7033670843842498835[24] = -state[5];
   out_7033670843842498835[25] = 0;
   out_7033670843842498835[26] = state[3];
   out_7033670843842498835[27] = 0;
   out_7033670843842498835[28] = 0;
   out_7033670843842498835[29] = 0;
   out_7033670843842498835[30] = 0;
   out_7033670843842498835[31] = 1;
   out_7033670843842498835[32] = 0;
   out_7033670843842498835[33] = 0;
   out_7033670843842498835[34] = 1;
   out_7033670843842498835[35] = 0;
   out_7033670843842498835[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_7033670843842498835[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_7033670843842498835[38] = 0;
   out_7033670843842498835[39] = -state[7];
   out_7033670843842498835[40] = state[6];
   out_7033670843842498835[41] = 0;
   out_7033670843842498835[42] = state[4];
   out_7033670843842498835[43] = -state[3];
   out_7033670843842498835[44] = 0;
   out_7033670843842498835[45] = 0;
   out_7033670843842498835[46] = 0;
   out_7033670843842498835[47] = 0;
   out_7033670843842498835[48] = 0;
   out_7033670843842498835[49] = 0;
   out_7033670843842498835[50] = 1;
   out_7033670843842498835[51] = 0;
   out_7033670843842498835[52] = 0;
   out_7033670843842498835[53] = 1;
}
void h_13(double *state, double *unused, double *out_6433690639651374814) {
   out_6433690639651374814[0] = state[3];
   out_6433690639651374814[1] = state[4];
   out_6433690639651374814[2] = state[5];
}
void H_13(double *state, double *unused, double *out_8877359957525670320) {
   out_8877359957525670320[0] = 0;
   out_8877359957525670320[1] = 0;
   out_8877359957525670320[2] = 0;
   out_8877359957525670320[3] = 1;
   out_8877359957525670320[4] = 0;
   out_8877359957525670320[5] = 0;
   out_8877359957525670320[6] = 0;
   out_8877359957525670320[7] = 0;
   out_8877359957525670320[8] = 0;
   out_8877359957525670320[9] = 0;
   out_8877359957525670320[10] = 0;
   out_8877359957525670320[11] = 0;
   out_8877359957525670320[12] = 0;
   out_8877359957525670320[13] = 0;
   out_8877359957525670320[14] = 0;
   out_8877359957525670320[15] = 0;
   out_8877359957525670320[16] = 0;
   out_8877359957525670320[17] = 0;
   out_8877359957525670320[18] = 0;
   out_8877359957525670320[19] = 0;
   out_8877359957525670320[20] = 0;
   out_8877359957525670320[21] = 0;
   out_8877359957525670320[22] = 1;
   out_8877359957525670320[23] = 0;
   out_8877359957525670320[24] = 0;
   out_8877359957525670320[25] = 0;
   out_8877359957525670320[26] = 0;
   out_8877359957525670320[27] = 0;
   out_8877359957525670320[28] = 0;
   out_8877359957525670320[29] = 0;
   out_8877359957525670320[30] = 0;
   out_8877359957525670320[31] = 0;
   out_8877359957525670320[32] = 0;
   out_8877359957525670320[33] = 0;
   out_8877359957525670320[34] = 0;
   out_8877359957525670320[35] = 0;
   out_8877359957525670320[36] = 0;
   out_8877359957525670320[37] = 0;
   out_8877359957525670320[38] = 0;
   out_8877359957525670320[39] = 0;
   out_8877359957525670320[40] = 0;
   out_8877359957525670320[41] = 1;
   out_8877359957525670320[42] = 0;
   out_8877359957525670320[43] = 0;
   out_8877359957525670320[44] = 0;
   out_8877359957525670320[45] = 0;
   out_8877359957525670320[46] = 0;
   out_8877359957525670320[47] = 0;
   out_8877359957525670320[48] = 0;
   out_8877359957525670320[49] = 0;
   out_8877359957525670320[50] = 0;
   out_8877359957525670320[51] = 0;
   out_8877359957525670320[52] = 0;
   out_8877359957525670320[53] = 0;
}
void h_14(double *state, double *unused, double *out_5481286407513675446) {
   out_5481286407513675446[0] = state[6];
   out_5481286407513675446[1] = state[7];
   out_5481286407513675446[2] = state[8];
}
void H_14(double *state, double *unused, double *out_2582297699897965223) {
   out_2582297699897965223[0] = 0;
   out_2582297699897965223[1] = 0;
   out_2582297699897965223[2] = 0;
   out_2582297699897965223[3] = 0;
   out_2582297699897965223[4] = 0;
   out_2582297699897965223[5] = 0;
   out_2582297699897965223[6] = 1;
   out_2582297699897965223[7] = 0;
   out_2582297699897965223[8] = 0;
   out_2582297699897965223[9] = 0;
   out_2582297699897965223[10] = 0;
   out_2582297699897965223[11] = 0;
   out_2582297699897965223[12] = 0;
   out_2582297699897965223[13] = 0;
   out_2582297699897965223[14] = 0;
   out_2582297699897965223[15] = 0;
   out_2582297699897965223[16] = 0;
   out_2582297699897965223[17] = 0;
   out_2582297699897965223[18] = 0;
   out_2582297699897965223[19] = 0;
   out_2582297699897965223[20] = 0;
   out_2582297699897965223[21] = 0;
   out_2582297699897965223[22] = 0;
   out_2582297699897965223[23] = 0;
   out_2582297699897965223[24] = 0;
   out_2582297699897965223[25] = 1;
   out_2582297699897965223[26] = 0;
   out_2582297699897965223[27] = 0;
   out_2582297699897965223[28] = 0;
   out_2582297699897965223[29] = 0;
   out_2582297699897965223[30] = 0;
   out_2582297699897965223[31] = 0;
   out_2582297699897965223[32] = 0;
   out_2582297699897965223[33] = 0;
   out_2582297699897965223[34] = 0;
   out_2582297699897965223[35] = 0;
   out_2582297699897965223[36] = 0;
   out_2582297699897965223[37] = 0;
   out_2582297699897965223[38] = 0;
   out_2582297699897965223[39] = 0;
   out_2582297699897965223[40] = 0;
   out_2582297699897965223[41] = 0;
   out_2582297699897965223[42] = 0;
   out_2582297699897965223[43] = 0;
   out_2582297699897965223[44] = 1;
   out_2582297699897965223[45] = 0;
   out_2582297699897965223[46] = 0;
   out_2582297699897965223[47] = 0;
   out_2582297699897965223[48] = 0;
   out_2582297699897965223[49] = 0;
   out_2582297699897965223[50] = 0;
   out_2582297699897965223[51] = 0;
   out_2582297699897965223[52] = 0;
   out_2582297699897965223[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_563888458024996609) {
  err_fun(nom_x, delta_x, out_563888458024996609);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_2827031068694636390) {
  inv_err_fun(nom_x, true_x, out_2827031068694636390);
}
void pose_H_mod_fun(double *state, double *out_1263436547497383287) {
  H_mod_fun(state, out_1263436547497383287);
}
void pose_f_fun(double *state, double dt, double *out_4109988172822782757) {
  f_fun(state,  dt, out_4109988172822782757);
}
void pose_F_fun(double *state, double dt, double *out_1638847560690775657) {
  F_fun(state,  dt, out_1638847560690775657);
}
void pose_h_4(double *state, double *unused, double *out_3140546782986528373) {
  h_4(state, unused, out_3140546782986528373);
}
void pose_H_4(double *state, double *unused, double *out_5665086132193337519) {
  H_4(state, unused, out_5665086132193337519);
}
void pose_h_10(double *state, double *unused, double *out_1047681176706420091) {
  h_10(state, unused, out_1047681176706420091);
}
void pose_H_10(double *state, double *unused, double *out_7033670843842498835) {
  H_10(state, unused, out_7033670843842498835);
}
void pose_h_13(double *state, double *unused, double *out_6433690639651374814) {
  h_13(state, unused, out_6433690639651374814);
}
void pose_H_13(double *state, double *unused, double *out_8877359957525670320) {
  H_13(state, unused, out_8877359957525670320);
}
void pose_h_14(double *state, double *unused, double *out_5481286407513675446) {
  h_14(state, unused, out_5481286407513675446);
}
void pose_H_14(double *state, double *unused, double *out_2582297699897965223) {
  H_14(state, unused, out_2582297699897965223);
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
