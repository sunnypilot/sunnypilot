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
void err_fun(double *nom_x, double *delta_x, double *out_4769324933650846722) {
   out_4769324933650846722[0] = delta_x[0] + nom_x[0];
   out_4769324933650846722[1] = delta_x[1] + nom_x[1];
   out_4769324933650846722[2] = delta_x[2] + nom_x[2];
   out_4769324933650846722[3] = delta_x[3] + nom_x[3];
   out_4769324933650846722[4] = delta_x[4] + nom_x[4];
   out_4769324933650846722[5] = delta_x[5] + nom_x[5];
   out_4769324933650846722[6] = delta_x[6] + nom_x[6];
   out_4769324933650846722[7] = delta_x[7] + nom_x[7];
   out_4769324933650846722[8] = delta_x[8] + nom_x[8];
   out_4769324933650846722[9] = delta_x[9] + nom_x[9];
   out_4769324933650846722[10] = delta_x[10] + nom_x[10];
   out_4769324933650846722[11] = delta_x[11] + nom_x[11];
   out_4769324933650846722[12] = delta_x[12] + nom_x[12];
   out_4769324933650846722[13] = delta_x[13] + nom_x[13];
   out_4769324933650846722[14] = delta_x[14] + nom_x[14];
   out_4769324933650846722[15] = delta_x[15] + nom_x[15];
   out_4769324933650846722[16] = delta_x[16] + nom_x[16];
   out_4769324933650846722[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_3486934543231984208) {
   out_3486934543231984208[0] = -nom_x[0] + true_x[0];
   out_3486934543231984208[1] = -nom_x[1] + true_x[1];
   out_3486934543231984208[2] = -nom_x[2] + true_x[2];
   out_3486934543231984208[3] = -nom_x[3] + true_x[3];
   out_3486934543231984208[4] = -nom_x[4] + true_x[4];
   out_3486934543231984208[5] = -nom_x[5] + true_x[5];
   out_3486934543231984208[6] = -nom_x[6] + true_x[6];
   out_3486934543231984208[7] = -nom_x[7] + true_x[7];
   out_3486934543231984208[8] = -nom_x[8] + true_x[8];
   out_3486934543231984208[9] = -nom_x[9] + true_x[9];
   out_3486934543231984208[10] = -nom_x[10] + true_x[10];
   out_3486934543231984208[11] = -nom_x[11] + true_x[11];
   out_3486934543231984208[12] = -nom_x[12] + true_x[12];
   out_3486934543231984208[13] = -nom_x[13] + true_x[13];
   out_3486934543231984208[14] = -nom_x[14] + true_x[14];
   out_3486934543231984208[15] = -nom_x[15] + true_x[15];
   out_3486934543231984208[16] = -nom_x[16] + true_x[16];
   out_3486934543231984208[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_9078598324357717598) {
   out_9078598324357717598[0] = 1.0;
   out_9078598324357717598[1] = 0.0;
   out_9078598324357717598[2] = 0.0;
   out_9078598324357717598[3] = 0.0;
   out_9078598324357717598[4] = 0.0;
   out_9078598324357717598[5] = 0.0;
   out_9078598324357717598[6] = 0.0;
   out_9078598324357717598[7] = 0.0;
   out_9078598324357717598[8] = 0.0;
   out_9078598324357717598[9] = 0.0;
   out_9078598324357717598[10] = 0.0;
   out_9078598324357717598[11] = 0.0;
   out_9078598324357717598[12] = 0.0;
   out_9078598324357717598[13] = 0.0;
   out_9078598324357717598[14] = 0.0;
   out_9078598324357717598[15] = 0.0;
   out_9078598324357717598[16] = 0.0;
   out_9078598324357717598[17] = 0.0;
   out_9078598324357717598[18] = 0.0;
   out_9078598324357717598[19] = 1.0;
   out_9078598324357717598[20] = 0.0;
   out_9078598324357717598[21] = 0.0;
   out_9078598324357717598[22] = 0.0;
   out_9078598324357717598[23] = 0.0;
   out_9078598324357717598[24] = 0.0;
   out_9078598324357717598[25] = 0.0;
   out_9078598324357717598[26] = 0.0;
   out_9078598324357717598[27] = 0.0;
   out_9078598324357717598[28] = 0.0;
   out_9078598324357717598[29] = 0.0;
   out_9078598324357717598[30] = 0.0;
   out_9078598324357717598[31] = 0.0;
   out_9078598324357717598[32] = 0.0;
   out_9078598324357717598[33] = 0.0;
   out_9078598324357717598[34] = 0.0;
   out_9078598324357717598[35] = 0.0;
   out_9078598324357717598[36] = 0.0;
   out_9078598324357717598[37] = 0.0;
   out_9078598324357717598[38] = 1.0;
   out_9078598324357717598[39] = 0.0;
   out_9078598324357717598[40] = 0.0;
   out_9078598324357717598[41] = 0.0;
   out_9078598324357717598[42] = 0.0;
   out_9078598324357717598[43] = 0.0;
   out_9078598324357717598[44] = 0.0;
   out_9078598324357717598[45] = 0.0;
   out_9078598324357717598[46] = 0.0;
   out_9078598324357717598[47] = 0.0;
   out_9078598324357717598[48] = 0.0;
   out_9078598324357717598[49] = 0.0;
   out_9078598324357717598[50] = 0.0;
   out_9078598324357717598[51] = 0.0;
   out_9078598324357717598[52] = 0.0;
   out_9078598324357717598[53] = 0.0;
   out_9078598324357717598[54] = 0.0;
   out_9078598324357717598[55] = 0.0;
   out_9078598324357717598[56] = 0.0;
   out_9078598324357717598[57] = 1.0;
   out_9078598324357717598[58] = 0.0;
   out_9078598324357717598[59] = 0.0;
   out_9078598324357717598[60] = 0.0;
   out_9078598324357717598[61] = 0.0;
   out_9078598324357717598[62] = 0.0;
   out_9078598324357717598[63] = 0.0;
   out_9078598324357717598[64] = 0.0;
   out_9078598324357717598[65] = 0.0;
   out_9078598324357717598[66] = 0.0;
   out_9078598324357717598[67] = 0.0;
   out_9078598324357717598[68] = 0.0;
   out_9078598324357717598[69] = 0.0;
   out_9078598324357717598[70] = 0.0;
   out_9078598324357717598[71] = 0.0;
   out_9078598324357717598[72] = 0.0;
   out_9078598324357717598[73] = 0.0;
   out_9078598324357717598[74] = 0.0;
   out_9078598324357717598[75] = 0.0;
   out_9078598324357717598[76] = 1.0;
   out_9078598324357717598[77] = 0.0;
   out_9078598324357717598[78] = 0.0;
   out_9078598324357717598[79] = 0.0;
   out_9078598324357717598[80] = 0.0;
   out_9078598324357717598[81] = 0.0;
   out_9078598324357717598[82] = 0.0;
   out_9078598324357717598[83] = 0.0;
   out_9078598324357717598[84] = 0.0;
   out_9078598324357717598[85] = 0.0;
   out_9078598324357717598[86] = 0.0;
   out_9078598324357717598[87] = 0.0;
   out_9078598324357717598[88] = 0.0;
   out_9078598324357717598[89] = 0.0;
   out_9078598324357717598[90] = 0.0;
   out_9078598324357717598[91] = 0.0;
   out_9078598324357717598[92] = 0.0;
   out_9078598324357717598[93] = 0.0;
   out_9078598324357717598[94] = 0.0;
   out_9078598324357717598[95] = 1.0;
   out_9078598324357717598[96] = 0.0;
   out_9078598324357717598[97] = 0.0;
   out_9078598324357717598[98] = 0.0;
   out_9078598324357717598[99] = 0.0;
   out_9078598324357717598[100] = 0.0;
   out_9078598324357717598[101] = 0.0;
   out_9078598324357717598[102] = 0.0;
   out_9078598324357717598[103] = 0.0;
   out_9078598324357717598[104] = 0.0;
   out_9078598324357717598[105] = 0.0;
   out_9078598324357717598[106] = 0.0;
   out_9078598324357717598[107] = 0.0;
   out_9078598324357717598[108] = 0.0;
   out_9078598324357717598[109] = 0.0;
   out_9078598324357717598[110] = 0.0;
   out_9078598324357717598[111] = 0.0;
   out_9078598324357717598[112] = 0.0;
   out_9078598324357717598[113] = 0.0;
   out_9078598324357717598[114] = 1.0;
   out_9078598324357717598[115] = 0.0;
   out_9078598324357717598[116] = 0.0;
   out_9078598324357717598[117] = 0.0;
   out_9078598324357717598[118] = 0.0;
   out_9078598324357717598[119] = 0.0;
   out_9078598324357717598[120] = 0.0;
   out_9078598324357717598[121] = 0.0;
   out_9078598324357717598[122] = 0.0;
   out_9078598324357717598[123] = 0.0;
   out_9078598324357717598[124] = 0.0;
   out_9078598324357717598[125] = 0.0;
   out_9078598324357717598[126] = 0.0;
   out_9078598324357717598[127] = 0.0;
   out_9078598324357717598[128] = 0.0;
   out_9078598324357717598[129] = 0.0;
   out_9078598324357717598[130] = 0.0;
   out_9078598324357717598[131] = 0.0;
   out_9078598324357717598[132] = 0.0;
   out_9078598324357717598[133] = 1.0;
   out_9078598324357717598[134] = 0.0;
   out_9078598324357717598[135] = 0.0;
   out_9078598324357717598[136] = 0.0;
   out_9078598324357717598[137] = 0.0;
   out_9078598324357717598[138] = 0.0;
   out_9078598324357717598[139] = 0.0;
   out_9078598324357717598[140] = 0.0;
   out_9078598324357717598[141] = 0.0;
   out_9078598324357717598[142] = 0.0;
   out_9078598324357717598[143] = 0.0;
   out_9078598324357717598[144] = 0.0;
   out_9078598324357717598[145] = 0.0;
   out_9078598324357717598[146] = 0.0;
   out_9078598324357717598[147] = 0.0;
   out_9078598324357717598[148] = 0.0;
   out_9078598324357717598[149] = 0.0;
   out_9078598324357717598[150] = 0.0;
   out_9078598324357717598[151] = 0.0;
   out_9078598324357717598[152] = 1.0;
   out_9078598324357717598[153] = 0.0;
   out_9078598324357717598[154] = 0.0;
   out_9078598324357717598[155] = 0.0;
   out_9078598324357717598[156] = 0.0;
   out_9078598324357717598[157] = 0.0;
   out_9078598324357717598[158] = 0.0;
   out_9078598324357717598[159] = 0.0;
   out_9078598324357717598[160] = 0.0;
   out_9078598324357717598[161] = 0.0;
   out_9078598324357717598[162] = 0.0;
   out_9078598324357717598[163] = 0.0;
   out_9078598324357717598[164] = 0.0;
   out_9078598324357717598[165] = 0.0;
   out_9078598324357717598[166] = 0.0;
   out_9078598324357717598[167] = 0.0;
   out_9078598324357717598[168] = 0.0;
   out_9078598324357717598[169] = 0.0;
   out_9078598324357717598[170] = 0.0;
   out_9078598324357717598[171] = 1.0;
   out_9078598324357717598[172] = 0.0;
   out_9078598324357717598[173] = 0.0;
   out_9078598324357717598[174] = 0.0;
   out_9078598324357717598[175] = 0.0;
   out_9078598324357717598[176] = 0.0;
   out_9078598324357717598[177] = 0.0;
   out_9078598324357717598[178] = 0.0;
   out_9078598324357717598[179] = 0.0;
   out_9078598324357717598[180] = 0.0;
   out_9078598324357717598[181] = 0.0;
   out_9078598324357717598[182] = 0.0;
   out_9078598324357717598[183] = 0.0;
   out_9078598324357717598[184] = 0.0;
   out_9078598324357717598[185] = 0.0;
   out_9078598324357717598[186] = 0.0;
   out_9078598324357717598[187] = 0.0;
   out_9078598324357717598[188] = 0.0;
   out_9078598324357717598[189] = 0.0;
   out_9078598324357717598[190] = 1.0;
   out_9078598324357717598[191] = 0.0;
   out_9078598324357717598[192] = 0.0;
   out_9078598324357717598[193] = 0.0;
   out_9078598324357717598[194] = 0.0;
   out_9078598324357717598[195] = 0.0;
   out_9078598324357717598[196] = 0.0;
   out_9078598324357717598[197] = 0.0;
   out_9078598324357717598[198] = 0.0;
   out_9078598324357717598[199] = 0.0;
   out_9078598324357717598[200] = 0.0;
   out_9078598324357717598[201] = 0.0;
   out_9078598324357717598[202] = 0.0;
   out_9078598324357717598[203] = 0.0;
   out_9078598324357717598[204] = 0.0;
   out_9078598324357717598[205] = 0.0;
   out_9078598324357717598[206] = 0.0;
   out_9078598324357717598[207] = 0.0;
   out_9078598324357717598[208] = 0.0;
   out_9078598324357717598[209] = 1.0;
   out_9078598324357717598[210] = 0.0;
   out_9078598324357717598[211] = 0.0;
   out_9078598324357717598[212] = 0.0;
   out_9078598324357717598[213] = 0.0;
   out_9078598324357717598[214] = 0.0;
   out_9078598324357717598[215] = 0.0;
   out_9078598324357717598[216] = 0.0;
   out_9078598324357717598[217] = 0.0;
   out_9078598324357717598[218] = 0.0;
   out_9078598324357717598[219] = 0.0;
   out_9078598324357717598[220] = 0.0;
   out_9078598324357717598[221] = 0.0;
   out_9078598324357717598[222] = 0.0;
   out_9078598324357717598[223] = 0.0;
   out_9078598324357717598[224] = 0.0;
   out_9078598324357717598[225] = 0.0;
   out_9078598324357717598[226] = 0.0;
   out_9078598324357717598[227] = 0.0;
   out_9078598324357717598[228] = 1.0;
   out_9078598324357717598[229] = 0.0;
   out_9078598324357717598[230] = 0.0;
   out_9078598324357717598[231] = 0.0;
   out_9078598324357717598[232] = 0.0;
   out_9078598324357717598[233] = 0.0;
   out_9078598324357717598[234] = 0.0;
   out_9078598324357717598[235] = 0.0;
   out_9078598324357717598[236] = 0.0;
   out_9078598324357717598[237] = 0.0;
   out_9078598324357717598[238] = 0.0;
   out_9078598324357717598[239] = 0.0;
   out_9078598324357717598[240] = 0.0;
   out_9078598324357717598[241] = 0.0;
   out_9078598324357717598[242] = 0.0;
   out_9078598324357717598[243] = 0.0;
   out_9078598324357717598[244] = 0.0;
   out_9078598324357717598[245] = 0.0;
   out_9078598324357717598[246] = 0.0;
   out_9078598324357717598[247] = 1.0;
   out_9078598324357717598[248] = 0.0;
   out_9078598324357717598[249] = 0.0;
   out_9078598324357717598[250] = 0.0;
   out_9078598324357717598[251] = 0.0;
   out_9078598324357717598[252] = 0.0;
   out_9078598324357717598[253] = 0.0;
   out_9078598324357717598[254] = 0.0;
   out_9078598324357717598[255] = 0.0;
   out_9078598324357717598[256] = 0.0;
   out_9078598324357717598[257] = 0.0;
   out_9078598324357717598[258] = 0.0;
   out_9078598324357717598[259] = 0.0;
   out_9078598324357717598[260] = 0.0;
   out_9078598324357717598[261] = 0.0;
   out_9078598324357717598[262] = 0.0;
   out_9078598324357717598[263] = 0.0;
   out_9078598324357717598[264] = 0.0;
   out_9078598324357717598[265] = 0.0;
   out_9078598324357717598[266] = 1.0;
   out_9078598324357717598[267] = 0.0;
   out_9078598324357717598[268] = 0.0;
   out_9078598324357717598[269] = 0.0;
   out_9078598324357717598[270] = 0.0;
   out_9078598324357717598[271] = 0.0;
   out_9078598324357717598[272] = 0.0;
   out_9078598324357717598[273] = 0.0;
   out_9078598324357717598[274] = 0.0;
   out_9078598324357717598[275] = 0.0;
   out_9078598324357717598[276] = 0.0;
   out_9078598324357717598[277] = 0.0;
   out_9078598324357717598[278] = 0.0;
   out_9078598324357717598[279] = 0.0;
   out_9078598324357717598[280] = 0.0;
   out_9078598324357717598[281] = 0.0;
   out_9078598324357717598[282] = 0.0;
   out_9078598324357717598[283] = 0.0;
   out_9078598324357717598[284] = 0.0;
   out_9078598324357717598[285] = 1.0;
   out_9078598324357717598[286] = 0.0;
   out_9078598324357717598[287] = 0.0;
   out_9078598324357717598[288] = 0.0;
   out_9078598324357717598[289] = 0.0;
   out_9078598324357717598[290] = 0.0;
   out_9078598324357717598[291] = 0.0;
   out_9078598324357717598[292] = 0.0;
   out_9078598324357717598[293] = 0.0;
   out_9078598324357717598[294] = 0.0;
   out_9078598324357717598[295] = 0.0;
   out_9078598324357717598[296] = 0.0;
   out_9078598324357717598[297] = 0.0;
   out_9078598324357717598[298] = 0.0;
   out_9078598324357717598[299] = 0.0;
   out_9078598324357717598[300] = 0.0;
   out_9078598324357717598[301] = 0.0;
   out_9078598324357717598[302] = 0.0;
   out_9078598324357717598[303] = 0.0;
   out_9078598324357717598[304] = 1.0;
   out_9078598324357717598[305] = 0.0;
   out_9078598324357717598[306] = 0.0;
   out_9078598324357717598[307] = 0.0;
   out_9078598324357717598[308] = 0.0;
   out_9078598324357717598[309] = 0.0;
   out_9078598324357717598[310] = 0.0;
   out_9078598324357717598[311] = 0.0;
   out_9078598324357717598[312] = 0.0;
   out_9078598324357717598[313] = 0.0;
   out_9078598324357717598[314] = 0.0;
   out_9078598324357717598[315] = 0.0;
   out_9078598324357717598[316] = 0.0;
   out_9078598324357717598[317] = 0.0;
   out_9078598324357717598[318] = 0.0;
   out_9078598324357717598[319] = 0.0;
   out_9078598324357717598[320] = 0.0;
   out_9078598324357717598[321] = 0.0;
   out_9078598324357717598[322] = 0.0;
   out_9078598324357717598[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_2503231771119631788) {
   out_2503231771119631788[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_2503231771119631788[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_2503231771119631788[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_2503231771119631788[3] = dt*state[12] + state[3];
   out_2503231771119631788[4] = dt*state[13] + state[4];
   out_2503231771119631788[5] = dt*state[14] + state[5];
   out_2503231771119631788[6] = state[6];
   out_2503231771119631788[7] = state[7];
   out_2503231771119631788[8] = state[8];
   out_2503231771119631788[9] = state[9];
   out_2503231771119631788[10] = state[10];
   out_2503231771119631788[11] = state[11];
   out_2503231771119631788[12] = state[12];
   out_2503231771119631788[13] = state[13];
   out_2503231771119631788[14] = state[14];
   out_2503231771119631788[15] = state[15];
   out_2503231771119631788[16] = state[16];
   out_2503231771119631788[17] = state[17];
}
void F_fun(double *state, double dt, double *out_8061327518196499361) {
   out_8061327518196499361[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8061327518196499361[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8061327518196499361[2] = 0;
   out_8061327518196499361[3] = 0;
   out_8061327518196499361[4] = 0;
   out_8061327518196499361[5] = 0;
   out_8061327518196499361[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8061327518196499361[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8061327518196499361[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8061327518196499361[9] = 0;
   out_8061327518196499361[10] = 0;
   out_8061327518196499361[11] = 0;
   out_8061327518196499361[12] = 0;
   out_8061327518196499361[13] = 0;
   out_8061327518196499361[14] = 0;
   out_8061327518196499361[15] = 0;
   out_8061327518196499361[16] = 0;
   out_8061327518196499361[17] = 0;
   out_8061327518196499361[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8061327518196499361[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8061327518196499361[20] = 0;
   out_8061327518196499361[21] = 0;
   out_8061327518196499361[22] = 0;
   out_8061327518196499361[23] = 0;
   out_8061327518196499361[24] = 0;
   out_8061327518196499361[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8061327518196499361[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8061327518196499361[27] = 0;
   out_8061327518196499361[28] = 0;
   out_8061327518196499361[29] = 0;
   out_8061327518196499361[30] = 0;
   out_8061327518196499361[31] = 0;
   out_8061327518196499361[32] = 0;
   out_8061327518196499361[33] = 0;
   out_8061327518196499361[34] = 0;
   out_8061327518196499361[35] = 0;
   out_8061327518196499361[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8061327518196499361[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8061327518196499361[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8061327518196499361[39] = 0;
   out_8061327518196499361[40] = 0;
   out_8061327518196499361[41] = 0;
   out_8061327518196499361[42] = 0;
   out_8061327518196499361[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8061327518196499361[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8061327518196499361[45] = 0;
   out_8061327518196499361[46] = 0;
   out_8061327518196499361[47] = 0;
   out_8061327518196499361[48] = 0;
   out_8061327518196499361[49] = 0;
   out_8061327518196499361[50] = 0;
   out_8061327518196499361[51] = 0;
   out_8061327518196499361[52] = 0;
   out_8061327518196499361[53] = 0;
   out_8061327518196499361[54] = 0;
   out_8061327518196499361[55] = 0;
   out_8061327518196499361[56] = 0;
   out_8061327518196499361[57] = 1;
   out_8061327518196499361[58] = 0;
   out_8061327518196499361[59] = 0;
   out_8061327518196499361[60] = 0;
   out_8061327518196499361[61] = 0;
   out_8061327518196499361[62] = 0;
   out_8061327518196499361[63] = 0;
   out_8061327518196499361[64] = 0;
   out_8061327518196499361[65] = 0;
   out_8061327518196499361[66] = dt;
   out_8061327518196499361[67] = 0;
   out_8061327518196499361[68] = 0;
   out_8061327518196499361[69] = 0;
   out_8061327518196499361[70] = 0;
   out_8061327518196499361[71] = 0;
   out_8061327518196499361[72] = 0;
   out_8061327518196499361[73] = 0;
   out_8061327518196499361[74] = 0;
   out_8061327518196499361[75] = 0;
   out_8061327518196499361[76] = 1;
   out_8061327518196499361[77] = 0;
   out_8061327518196499361[78] = 0;
   out_8061327518196499361[79] = 0;
   out_8061327518196499361[80] = 0;
   out_8061327518196499361[81] = 0;
   out_8061327518196499361[82] = 0;
   out_8061327518196499361[83] = 0;
   out_8061327518196499361[84] = 0;
   out_8061327518196499361[85] = dt;
   out_8061327518196499361[86] = 0;
   out_8061327518196499361[87] = 0;
   out_8061327518196499361[88] = 0;
   out_8061327518196499361[89] = 0;
   out_8061327518196499361[90] = 0;
   out_8061327518196499361[91] = 0;
   out_8061327518196499361[92] = 0;
   out_8061327518196499361[93] = 0;
   out_8061327518196499361[94] = 0;
   out_8061327518196499361[95] = 1;
   out_8061327518196499361[96] = 0;
   out_8061327518196499361[97] = 0;
   out_8061327518196499361[98] = 0;
   out_8061327518196499361[99] = 0;
   out_8061327518196499361[100] = 0;
   out_8061327518196499361[101] = 0;
   out_8061327518196499361[102] = 0;
   out_8061327518196499361[103] = 0;
   out_8061327518196499361[104] = dt;
   out_8061327518196499361[105] = 0;
   out_8061327518196499361[106] = 0;
   out_8061327518196499361[107] = 0;
   out_8061327518196499361[108] = 0;
   out_8061327518196499361[109] = 0;
   out_8061327518196499361[110] = 0;
   out_8061327518196499361[111] = 0;
   out_8061327518196499361[112] = 0;
   out_8061327518196499361[113] = 0;
   out_8061327518196499361[114] = 1;
   out_8061327518196499361[115] = 0;
   out_8061327518196499361[116] = 0;
   out_8061327518196499361[117] = 0;
   out_8061327518196499361[118] = 0;
   out_8061327518196499361[119] = 0;
   out_8061327518196499361[120] = 0;
   out_8061327518196499361[121] = 0;
   out_8061327518196499361[122] = 0;
   out_8061327518196499361[123] = 0;
   out_8061327518196499361[124] = 0;
   out_8061327518196499361[125] = 0;
   out_8061327518196499361[126] = 0;
   out_8061327518196499361[127] = 0;
   out_8061327518196499361[128] = 0;
   out_8061327518196499361[129] = 0;
   out_8061327518196499361[130] = 0;
   out_8061327518196499361[131] = 0;
   out_8061327518196499361[132] = 0;
   out_8061327518196499361[133] = 1;
   out_8061327518196499361[134] = 0;
   out_8061327518196499361[135] = 0;
   out_8061327518196499361[136] = 0;
   out_8061327518196499361[137] = 0;
   out_8061327518196499361[138] = 0;
   out_8061327518196499361[139] = 0;
   out_8061327518196499361[140] = 0;
   out_8061327518196499361[141] = 0;
   out_8061327518196499361[142] = 0;
   out_8061327518196499361[143] = 0;
   out_8061327518196499361[144] = 0;
   out_8061327518196499361[145] = 0;
   out_8061327518196499361[146] = 0;
   out_8061327518196499361[147] = 0;
   out_8061327518196499361[148] = 0;
   out_8061327518196499361[149] = 0;
   out_8061327518196499361[150] = 0;
   out_8061327518196499361[151] = 0;
   out_8061327518196499361[152] = 1;
   out_8061327518196499361[153] = 0;
   out_8061327518196499361[154] = 0;
   out_8061327518196499361[155] = 0;
   out_8061327518196499361[156] = 0;
   out_8061327518196499361[157] = 0;
   out_8061327518196499361[158] = 0;
   out_8061327518196499361[159] = 0;
   out_8061327518196499361[160] = 0;
   out_8061327518196499361[161] = 0;
   out_8061327518196499361[162] = 0;
   out_8061327518196499361[163] = 0;
   out_8061327518196499361[164] = 0;
   out_8061327518196499361[165] = 0;
   out_8061327518196499361[166] = 0;
   out_8061327518196499361[167] = 0;
   out_8061327518196499361[168] = 0;
   out_8061327518196499361[169] = 0;
   out_8061327518196499361[170] = 0;
   out_8061327518196499361[171] = 1;
   out_8061327518196499361[172] = 0;
   out_8061327518196499361[173] = 0;
   out_8061327518196499361[174] = 0;
   out_8061327518196499361[175] = 0;
   out_8061327518196499361[176] = 0;
   out_8061327518196499361[177] = 0;
   out_8061327518196499361[178] = 0;
   out_8061327518196499361[179] = 0;
   out_8061327518196499361[180] = 0;
   out_8061327518196499361[181] = 0;
   out_8061327518196499361[182] = 0;
   out_8061327518196499361[183] = 0;
   out_8061327518196499361[184] = 0;
   out_8061327518196499361[185] = 0;
   out_8061327518196499361[186] = 0;
   out_8061327518196499361[187] = 0;
   out_8061327518196499361[188] = 0;
   out_8061327518196499361[189] = 0;
   out_8061327518196499361[190] = 1;
   out_8061327518196499361[191] = 0;
   out_8061327518196499361[192] = 0;
   out_8061327518196499361[193] = 0;
   out_8061327518196499361[194] = 0;
   out_8061327518196499361[195] = 0;
   out_8061327518196499361[196] = 0;
   out_8061327518196499361[197] = 0;
   out_8061327518196499361[198] = 0;
   out_8061327518196499361[199] = 0;
   out_8061327518196499361[200] = 0;
   out_8061327518196499361[201] = 0;
   out_8061327518196499361[202] = 0;
   out_8061327518196499361[203] = 0;
   out_8061327518196499361[204] = 0;
   out_8061327518196499361[205] = 0;
   out_8061327518196499361[206] = 0;
   out_8061327518196499361[207] = 0;
   out_8061327518196499361[208] = 0;
   out_8061327518196499361[209] = 1;
   out_8061327518196499361[210] = 0;
   out_8061327518196499361[211] = 0;
   out_8061327518196499361[212] = 0;
   out_8061327518196499361[213] = 0;
   out_8061327518196499361[214] = 0;
   out_8061327518196499361[215] = 0;
   out_8061327518196499361[216] = 0;
   out_8061327518196499361[217] = 0;
   out_8061327518196499361[218] = 0;
   out_8061327518196499361[219] = 0;
   out_8061327518196499361[220] = 0;
   out_8061327518196499361[221] = 0;
   out_8061327518196499361[222] = 0;
   out_8061327518196499361[223] = 0;
   out_8061327518196499361[224] = 0;
   out_8061327518196499361[225] = 0;
   out_8061327518196499361[226] = 0;
   out_8061327518196499361[227] = 0;
   out_8061327518196499361[228] = 1;
   out_8061327518196499361[229] = 0;
   out_8061327518196499361[230] = 0;
   out_8061327518196499361[231] = 0;
   out_8061327518196499361[232] = 0;
   out_8061327518196499361[233] = 0;
   out_8061327518196499361[234] = 0;
   out_8061327518196499361[235] = 0;
   out_8061327518196499361[236] = 0;
   out_8061327518196499361[237] = 0;
   out_8061327518196499361[238] = 0;
   out_8061327518196499361[239] = 0;
   out_8061327518196499361[240] = 0;
   out_8061327518196499361[241] = 0;
   out_8061327518196499361[242] = 0;
   out_8061327518196499361[243] = 0;
   out_8061327518196499361[244] = 0;
   out_8061327518196499361[245] = 0;
   out_8061327518196499361[246] = 0;
   out_8061327518196499361[247] = 1;
   out_8061327518196499361[248] = 0;
   out_8061327518196499361[249] = 0;
   out_8061327518196499361[250] = 0;
   out_8061327518196499361[251] = 0;
   out_8061327518196499361[252] = 0;
   out_8061327518196499361[253] = 0;
   out_8061327518196499361[254] = 0;
   out_8061327518196499361[255] = 0;
   out_8061327518196499361[256] = 0;
   out_8061327518196499361[257] = 0;
   out_8061327518196499361[258] = 0;
   out_8061327518196499361[259] = 0;
   out_8061327518196499361[260] = 0;
   out_8061327518196499361[261] = 0;
   out_8061327518196499361[262] = 0;
   out_8061327518196499361[263] = 0;
   out_8061327518196499361[264] = 0;
   out_8061327518196499361[265] = 0;
   out_8061327518196499361[266] = 1;
   out_8061327518196499361[267] = 0;
   out_8061327518196499361[268] = 0;
   out_8061327518196499361[269] = 0;
   out_8061327518196499361[270] = 0;
   out_8061327518196499361[271] = 0;
   out_8061327518196499361[272] = 0;
   out_8061327518196499361[273] = 0;
   out_8061327518196499361[274] = 0;
   out_8061327518196499361[275] = 0;
   out_8061327518196499361[276] = 0;
   out_8061327518196499361[277] = 0;
   out_8061327518196499361[278] = 0;
   out_8061327518196499361[279] = 0;
   out_8061327518196499361[280] = 0;
   out_8061327518196499361[281] = 0;
   out_8061327518196499361[282] = 0;
   out_8061327518196499361[283] = 0;
   out_8061327518196499361[284] = 0;
   out_8061327518196499361[285] = 1;
   out_8061327518196499361[286] = 0;
   out_8061327518196499361[287] = 0;
   out_8061327518196499361[288] = 0;
   out_8061327518196499361[289] = 0;
   out_8061327518196499361[290] = 0;
   out_8061327518196499361[291] = 0;
   out_8061327518196499361[292] = 0;
   out_8061327518196499361[293] = 0;
   out_8061327518196499361[294] = 0;
   out_8061327518196499361[295] = 0;
   out_8061327518196499361[296] = 0;
   out_8061327518196499361[297] = 0;
   out_8061327518196499361[298] = 0;
   out_8061327518196499361[299] = 0;
   out_8061327518196499361[300] = 0;
   out_8061327518196499361[301] = 0;
   out_8061327518196499361[302] = 0;
   out_8061327518196499361[303] = 0;
   out_8061327518196499361[304] = 1;
   out_8061327518196499361[305] = 0;
   out_8061327518196499361[306] = 0;
   out_8061327518196499361[307] = 0;
   out_8061327518196499361[308] = 0;
   out_8061327518196499361[309] = 0;
   out_8061327518196499361[310] = 0;
   out_8061327518196499361[311] = 0;
   out_8061327518196499361[312] = 0;
   out_8061327518196499361[313] = 0;
   out_8061327518196499361[314] = 0;
   out_8061327518196499361[315] = 0;
   out_8061327518196499361[316] = 0;
   out_8061327518196499361[317] = 0;
   out_8061327518196499361[318] = 0;
   out_8061327518196499361[319] = 0;
   out_8061327518196499361[320] = 0;
   out_8061327518196499361[321] = 0;
   out_8061327518196499361[322] = 0;
   out_8061327518196499361[323] = 1;
}
void h_4(double *state, double *unused, double *out_324652258673761326) {
   out_324652258673761326[0] = state[6] + state[9];
   out_324652258673761326[1] = state[7] + state[10];
   out_324652258673761326[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_2150075644666996792) {
   out_2150075644666996792[0] = 0;
   out_2150075644666996792[1] = 0;
   out_2150075644666996792[2] = 0;
   out_2150075644666996792[3] = 0;
   out_2150075644666996792[4] = 0;
   out_2150075644666996792[5] = 0;
   out_2150075644666996792[6] = 1;
   out_2150075644666996792[7] = 0;
   out_2150075644666996792[8] = 0;
   out_2150075644666996792[9] = 1;
   out_2150075644666996792[10] = 0;
   out_2150075644666996792[11] = 0;
   out_2150075644666996792[12] = 0;
   out_2150075644666996792[13] = 0;
   out_2150075644666996792[14] = 0;
   out_2150075644666996792[15] = 0;
   out_2150075644666996792[16] = 0;
   out_2150075644666996792[17] = 0;
   out_2150075644666996792[18] = 0;
   out_2150075644666996792[19] = 0;
   out_2150075644666996792[20] = 0;
   out_2150075644666996792[21] = 0;
   out_2150075644666996792[22] = 0;
   out_2150075644666996792[23] = 0;
   out_2150075644666996792[24] = 0;
   out_2150075644666996792[25] = 1;
   out_2150075644666996792[26] = 0;
   out_2150075644666996792[27] = 0;
   out_2150075644666996792[28] = 1;
   out_2150075644666996792[29] = 0;
   out_2150075644666996792[30] = 0;
   out_2150075644666996792[31] = 0;
   out_2150075644666996792[32] = 0;
   out_2150075644666996792[33] = 0;
   out_2150075644666996792[34] = 0;
   out_2150075644666996792[35] = 0;
   out_2150075644666996792[36] = 0;
   out_2150075644666996792[37] = 0;
   out_2150075644666996792[38] = 0;
   out_2150075644666996792[39] = 0;
   out_2150075644666996792[40] = 0;
   out_2150075644666996792[41] = 0;
   out_2150075644666996792[42] = 0;
   out_2150075644666996792[43] = 0;
   out_2150075644666996792[44] = 1;
   out_2150075644666996792[45] = 0;
   out_2150075644666996792[46] = 0;
   out_2150075644666996792[47] = 1;
   out_2150075644666996792[48] = 0;
   out_2150075644666996792[49] = 0;
   out_2150075644666996792[50] = 0;
   out_2150075644666996792[51] = 0;
   out_2150075644666996792[52] = 0;
   out_2150075644666996792[53] = 0;
}
void h_10(double *state, double *unused, double *out_6398256626351405119) {
   out_6398256626351405119[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_6398256626351405119[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_6398256626351405119[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_4069426687141990589) {
   out_4069426687141990589[0] = 0;
   out_4069426687141990589[1] = 9.8100000000000005*cos(state[1]);
   out_4069426687141990589[2] = 0;
   out_4069426687141990589[3] = 0;
   out_4069426687141990589[4] = -state[8];
   out_4069426687141990589[5] = state[7];
   out_4069426687141990589[6] = 0;
   out_4069426687141990589[7] = state[5];
   out_4069426687141990589[8] = -state[4];
   out_4069426687141990589[9] = 0;
   out_4069426687141990589[10] = 0;
   out_4069426687141990589[11] = 0;
   out_4069426687141990589[12] = 1;
   out_4069426687141990589[13] = 0;
   out_4069426687141990589[14] = 0;
   out_4069426687141990589[15] = 1;
   out_4069426687141990589[16] = 0;
   out_4069426687141990589[17] = 0;
   out_4069426687141990589[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_4069426687141990589[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_4069426687141990589[20] = 0;
   out_4069426687141990589[21] = state[8];
   out_4069426687141990589[22] = 0;
   out_4069426687141990589[23] = -state[6];
   out_4069426687141990589[24] = -state[5];
   out_4069426687141990589[25] = 0;
   out_4069426687141990589[26] = state[3];
   out_4069426687141990589[27] = 0;
   out_4069426687141990589[28] = 0;
   out_4069426687141990589[29] = 0;
   out_4069426687141990589[30] = 0;
   out_4069426687141990589[31] = 1;
   out_4069426687141990589[32] = 0;
   out_4069426687141990589[33] = 0;
   out_4069426687141990589[34] = 1;
   out_4069426687141990589[35] = 0;
   out_4069426687141990589[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_4069426687141990589[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_4069426687141990589[38] = 0;
   out_4069426687141990589[39] = -state[7];
   out_4069426687141990589[40] = state[6];
   out_4069426687141990589[41] = 0;
   out_4069426687141990589[42] = state[4];
   out_4069426687141990589[43] = -state[3];
   out_4069426687141990589[44] = 0;
   out_4069426687141990589[45] = 0;
   out_4069426687141990589[46] = 0;
   out_4069426687141990589[47] = 0;
   out_4069426687141990589[48] = 0;
   out_4069426687141990589[49] = 0;
   out_4069426687141990589[50] = 1;
   out_4069426687141990589[51] = 0;
   out_4069426687141990589[52] = 0;
   out_4069426687141990589[53] = 1;
}
void h_13(double *state, double *unused, double *out_5162889861477183877) {
   out_5162889861477183877[0] = state[3];
   out_5162889861477183877[1] = state[4];
   out_5162889861477183877[2] = state[5];
}
void H_13(double *state, double *unused, double *out_1062198180665336009) {
   out_1062198180665336009[0] = 0;
   out_1062198180665336009[1] = 0;
   out_1062198180665336009[2] = 0;
   out_1062198180665336009[3] = 1;
   out_1062198180665336009[4] = 0;
   out_1062198180665336009[5] = 0;
   out_1062198180665336009[6] = 0;
   out_1062198180665336009[7] = 0;
   out_1062198180665336009[8] = 0;
   out_1062198180665336009[9] = 0;
   out_1062198180665336009[10] = 0;
   out_1062198180665336009[11] = 0;
   out_1062198180665336009[12] = 0;
   out_1062198180665336009[13] = 0;
   out_1062198180665336009[14] = 0;
   out_1062198180665336009[15] = 0;
   out_1062198180665336009[16] = 0;
   out_1062198180665336009[17] = 0;
   out_1062198180665336009[18] = 0;
   out_1062198180665336009[19] = 0;
   out_1062198180665336009[20] = 0;
   out_1062198180665336009[21] = 0;
   out_1062198180665336009[22] = 1;
   out_1062198180665336009[23] = 0;
   out_1062198180665336009[24] = 0;
   out_1062198180665336009[25] = 0;
   out_1062198180665336009[26] = 0;
   out_1062198180665336009[27] = 0;
   out_1062198180665336009[28] = 0;
   out_1062198180665336009[29] = 0;
   out_1062198180665336009[30] = 0;
   out_1062198180665336009[31] = 0;
   out_1062198180665336009[32] = 0;
   out_1062198180665336009[33] = 0;
   out_1062198180665336009[34] = 0;
   out_1062198180665336009[35] = 0;
   out_1062198180665336009[36] = 0;
   out_1062198180665336009[37] = 0;
   out_1062198180665336009[38] = 0;
   out_1062198180665336009[39] = 0;
   out_1062198180665336009[40] = 0;
   out_1062198180665336009[41] = 1;
   out_1062198180665336009[42] = 0;
   out_1062198180665336009[43] = 0;
   out_1062198180665336009[44] = 0;
   out_1062198180665336009[45] = 0;
   out_1062198180665336009[46] = 0;
   out_1062198180665336009[47] = 0;
   out_1062198180665336009[48] = 0;
   out_1062198180665336009[49] = 0;
   out_1062198180665336009[50] = 0;
   out_1062198180665336009[51] = 0;
   out_1062198180665336009[52] = 0;
   out_1062198180665336009[53] = 0;
}
void h_14(double *state, double *unused, double *out_1343468255706959204) {
   out_1343468255706959204[0] = state[6];
   out_1343468255706959204[1] = state[7];
   out_1343468255706959204[2] = state[8];
}
void H_14(double *state, double *unused, double *out_5232864076962369088) {
   out_5232864076962369088[0] = 0;
   out_5232864076962369088[1] = 0;
   out_5232864076962369088[2] = 0;
   out_5232864076962369088[3] = 0;
   out_5232864076962369088[4] = 0;
   out_5232864076962369088[5] = 0;
   out_5232864076962369088[6] = 1;
   out_5232864076962369088[7] = 0;
   out_5232864076962369088[8] = 0;
   out_5232864076962369088[9] = 0;
   out_5232864076962369088[10] = 0;
   out_5232864076962369088[11] = 0;
   out_5232864076962369088[12] = 0;
   out_5232864076962369088[13] = 0;
   out_5232864076962369088[14] = 0;
   out_5232864076962369088[15] = 0;
   out_5232864076962369088[16] = 0;
   out_5232864076962369088[17] = 0;
   out_5232864076962369088[18] = 0;
   out_5232864076962369088[19] = 0;
   out_5232864076962369088[20] = 0;
   out_5232864076962369088[21] = 0;
   out_5232864076962369088[22] = 0;
   out_5232864076962369088[23] = 0;
   out_5232864076962369088[24] = 0;
   out_5232864076962369088[25] = 1;
   out_5232864076962369088[26] = 0;
   out_5232864076962369088[27] = 0;
   out_5232864076962369088[28] = 0;
   out_5232864076962369088[29] = 0;
   out_5232864076962369088[30] = 0;
   out_5232864076962369088[31] = 0;
   out_5232864076962369088[32] = 0;
   out_5232864076962369088[33] = 0;
   out_5232864076962369088[34] = 0;
   out_5232864076962369088[35] = 0;
   out_5232864076962369088[36] = 0;
   out_5232864076962369088[37] = 0;
   out_5232864076962369088[38] = 0;
   out_5232864076962369088[39] = 0;
   out_5232864076962369088[40] = 0;
   out_5232864076962369088[41] = 0;
   out_5232864076962369088[42] = 0;
   out_5232864076962369088[43] = 0;
   out_5232864076962369088[44] = 1;
   out_5232864076962369088[45] = 0;
   out_5232864076962369088[46] = 0;
   out_5232864076962369088[47] = 0;
   out_5232864076962369088[48] = 0;
   out_5232864076962369088[49] = 0;
   out_5232864076962369088[50] = 0;
   out_5232864076962369088[51] = 0;
   out_5232864076962369088[52] = 0;
   out_5232864076962369088[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_4769324933650846722) {
  err_fun(nom_x, delta_x, out_4769324933650846722);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_3486934543231984208) {
  inv_err_fun(nom_x, true_x, out_3486934543231984208);
}
void pose_H_mod_fun(double *state, double *out_9078598324357717598) {
  H_mod_fun(state, out_9078598324357717598);
}
void pose_f_fun(double *state, double dt, double *out_2503231771119631788) {
  f_fun(state,  dt, out_2503231771119631788);
}
void pose_F_fun(double *state, double dt, double *out_8061327518196499361) {
  F_fun(state,  dt, out_8061327518196499361);
}
void pose_h_4(double *state, double *unused, double *out_324652258673761326) {
  h_4(state, unused, out_324652258673761326);
}
void pose_H_4(double *state, double *unused, double *out_2150075644666996792) {
  H_4(state, unused, out_2150075644666996792);
}
void pose_h_10(double *state, double *unused, double *out_6398256626351405119) {
  h_10(state, unused, out_6398256626351405119);
}
void pose_H_10(double *state, double *unused, double *out_4069426687141990589) {
  H_10(state, unused, out_4069426687141990589);
}
void pose_h_13(double *state, double *unused, double *out_5162889861477183877) {
  h_13(state, unused, out_5162889861477183877);
}
void pose_H_13(double *state, double *unused, double *out_1062198180665336009) {
  H_13(state, unused, out_1062198180665336009);
}
void pose_h_14(double *state, double *unused, double *out_1343468255706959204) {
  h_14(state, unused, out_1343468255706959204);
}
void pose_H_14(double *state, double *unused, double *out_5232864076962369088) {
  H_14(state, unused, out_5232864076962369088);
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
