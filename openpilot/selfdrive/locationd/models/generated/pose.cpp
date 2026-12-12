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
void err_fun(double *nom_x, double *delta_x, double *out_2021445146392856714) {
   out_2021445146392856714[0] = delta_x[0] + nom_x[0];
   out_2021445146392856714[1] = delta_x[1] + nom_x[1];
   out_2021445146392856714[2] = delta_x[2] + nom_x[2];
   out_2021445146392856714[3] = delta_x[3] + nom_x[3];
   out_2021445146392856714[4] = delta_x[4] + nom_x[4];
   out_2021445146392856714[5] = delta_x[5] + nom_x[5];
   out_2021445146392856714[6] = delta_x[6] + nom_x[6];
   out_2021445146392856714[7] = delta_x[7] + nom_x[7];
   out_2021445146392856714[8] = delta_x[8] + nom_x[8];
   out_2021445146392856714[9] = delta_x[9] + nom_x[9];
   out_2021445146392856714[10] = delta_x[10] + nom_x[10];
   out_2021445146392856714[11] = delta_x[11] + nom_x[11];
   out_2021445146392856714[12] = delta_x[12] + nom_x[12];
   out_2021445146392856714[13] = delta_x[13] + nom_x[13];
   out_2021445146392856714[14] = delta_x[14] + nom_x[14];
   out_2021445146392856714[15] = delta_x[15] + nom_x[15];
   out_2021445146392856714[16] = delta_x[16] + nom_x[16];
   out_2021445146392856714[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_2650220839536158757) {
   out_2650220839536158757[0] = -nom_x[0] + true_x[0];
   out_2650220839536158757[1] = -nom_x[1] + true_x[1];
   out_2650220839536158757[2] = -nom_x[2] + true_x[2];
   out_2650220839536158757[3] = -nom_x[3] + true_x[3];
   out_2650220839536158757[4] = -nom_x[4] + true_x[4];
   out_2650220839536158757[5] = -nom_x[5] + true_x[5];
   out_2650220839536158757[6] = -nom_x[6] + true_x[6];
   out_2650220839536158757[7] = -nom_x[7] + true_x[7];
   out_2650220839536158757[8] = -nom_x[8] + true_x[8];
   out_2650220839536158757[9] = -nom_x[9] + true_x[9];
   out_2650220839536158757[10] = -nom_x[10] + true_x[10];
   out_2650220839536158757[11] = -nom_x[11] + true_x[11];
   out_2650220839536158757[12] = -nom_x[12] + true_x[12];
   out_2650220839536158757[13] = -nom_x[13] + true_x[13];
   out_2650220839536158757[14] = -nom_x[14] + true_x[14];
   out_2650220839536158757[15] = -nom_x[15] + true_x[15];
   out_2650220839536158757[16] = -nom_x[16] + true_x[16];
   out_2650220839536158757[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_137596970521270638) {
   out_137596970521270638[0] = 1.0;
   out_137596970521270638[1] = 0.0;
   out_137596970521270638[2] = 0.0;
   out_137596970521270638[3] = 0.0;
   out_137596970521270638[4] = 0.0;
   out_137596970521270638[5] = 0.0;
   out_137596970521270638[6] = 0.0;
   out_137596970521270638[7] = 0.0;
   out_137596970521270638[8] = 0.0;
   out_137596970521270638[9] = 0.0;
   out_137596970521270638[10] = 0.0;
   out_137596970521270638[11] = 0.0;
   out_137596970521270638[12] = 0.0;
   out_137596970521270638[13] = 0.0;
   out_137596970521270638[14] = 0.0;
   out_137596970521270638[15] = 0.0;
   out_137596970521270638[16] = 0.0;
   out_137596970521270638[17] = 0.0;
   out_137596970521270638[18] = 0.0;
   out_137596970521270638[19] = 1.0;
   out_137596970521270638[20] = 0.0;
   out_137596970521270638[21] = 0.0;
   out_137596970521270638[22] = 0.0;
   out_137596970521270638[23] = 0.0;
   out_137596970521270638[24] = 0.0;
   out_137596970521270638[25] = 0.0;
   out_137596970521270638[26] = 0.0;
   out_137596970521270638[27] = 0.0;
   out_137596970521270638[28] = 0.0;
   out_137596970521270638[29] = 0.0;
   out_137596970521270638[30] = 0.0;
   out_137596970521270638[31] = 0.0;
   out_137596970521270638[32] = 0.0;
   out_137596970521270638[33] = 0.0;
   out_137596970521270638[34] = 0.0;
   out_137596970521270638[35] = 0.0;
   out_137596970521270638[36] = 0.0;
   out_137596970521270638[37] = 0.0;
   out_137596970521270638[38] = 1.0;
   out_137596970521270638[39] = 0.0;
   out_137596970521270638[40] = 0.0;
   out_137596970521270638[41] = 0.0;
   out_137596970521270638[42] = 0.0;
   out_137596970521270638[43] = 0.0;
   out_137596970521270638[44] = 0.0;
   out_137596970521270638[45] = 0.0;
   out_137596970521270638[46] = 0.0;
   out_137596970521270638[47] = 0.0;
   out_137596970521270638[48] = 0.0;
   out_137596970521270638[49] = 0.0;
   out_137596970521270638[50] = 0.0;
   out_137596970521270638[51] = 0.0;
   out_137596970521270638[52] = 0.0;
   out_137596970521270638[53] = 0.0;
   out_137596970521270638[54] = 0.0;
   out_137596970521270638[55] = 0.0;
   out_137596970521270638[56] = 0.0;
   out_137596970521270638[57] = 1.0;
   out_137596970521270638[58] = 0.0;
   out_137596970521270638[59] = 0.0;
   out_137596970521270638[60] = 0.0;
   out_137596970521270638[61] = 0.0;
   out_137596970521270638[62] = 0.0;
   out_137596970521270638[63] = 0.0;
   out_137596970521270638[64] = 0.0;
   out_137596970521270638[65] = 0.0;
   out_137596970521270638[66] = 0.0;
   out_137596970521270638[67] = 0.0;
   out_137596970521270638[68] = 0.0;
   out_137596970521270638[69] = 0.0;
   out_137596970521270638[70] = 0.0;
   out_137596970521270638[71] = 0.0;
   out_137596970521270638[72] = 0.0;
   out_137596970521270638[73] = 0.0;
   out_137596970521270638[74] = 0.0;
   out_137596970521270638[75] = 0.0;
   out_137596970521270638[76] = 1.0;
   out_137596970521270638[77] = 0.0;
   out_137596970521270638[78] = 0.0;
   out_137596970521270638[79] = 0.0;
   out_137596970521270638[80] = 0.0;
   out_137596970521270638[81] = 0.0;
   out_137596970521270638[82] = 0.0;
   out_137596970521270638[83] = 0.0;
   out_137596970521270638[84] = 0.0;
   out_137596970521270638[85] = 0.0;
   out_137596970521270638[86] = 0.0;
   out_137596970521270638[87] = 0.0;
   out_137596970521270638[88] = 0.0;
   out_137596970521270638[89] = 0.0;
   out_137596970521270638[90] = 0.0;
   out_137596970521270638[91] = 0.0;
   out_137596970521270638[92] = 0.0;
   out_137596970521270638[93] = 0.0;
   out_137596970521270638[94] = 0.0;
   out_137596970521270638[95] = 1.0;
   out_137596970521270638[96] = 0.0;
   out_137596970521270638[97] = 0.0;
   out_137596970521270638[98] = 0.0;
   out_137596970521270638[99] = 0.0;
   out_137596970521270638[100] = 0.0;
   out_137596970521270638[101] = 0.0;
   out_137596970521270638[102] = 0.0;
   out_137596970521270638[103] = 0.0;
   out_137596970521270638[104] = 0.0;
   out_137596970521270638[105] = 0.0;
   out_137596970521270638[106] = 0.0;
   out_137596970521270638[107] = 0.0;
   out_137596970521270638[108] = 0.0;
   out_137596970521270638[109] = 0.0;
   out_137596970521270638[110] = 0.0;
   out_137596970521270638[111] = 0.0;
   out_137596970521270638[112] = 0.0;
   out_137596970521270638[113] = 0.0;
   out_137596970521270638[114] = 1.0;
   out_137596970521270638[115] = 0.0;
   out_137596970521270638[116] = 0.0;
   out_137596970521270638[117] = 0.0;
   out_137596970521270638[118] = 0.0;
   out_137596970521270638[119] = 0.0;
   out_137596970521270638[120] = 0.0;
   out_137596970521270638[121] = 0.0;
   out_137596970521270638[122] = 0.0;
   out_137596970521270638[123] = 0.0;
   out_137596970521270638[124] = 0.0;
   out_137596970521270638[125] = 0.0;
   out_137596970521270638[126] = 0.0;
   out_137596970521270638[127] = 0.0;
   out_137596970521270638[128] = 0.0;
   out_137596970521270638[129] = 0.0;
   out_137596970521270638[130] = 0.0;
   out_137596970521270638[131] = 0.0;
   out_137596970521270638[132] = 0.0;
   out_137596970521270638[133] = 1.0;
   out_137596970521270638[134] = 0.0;
   out_137596970521270638[135] = 0.0;
   out_137596970521270638[136] = 0.0;
   out_137596970521270638[137] = 0.0;
   out_137596970521270638[138] = 0.0;
   out_137596970521270638[139] = 0.0;
   out_137596970521270638[140] = 0.0;
   out_137596970521270638[141] = 0.0;
   out_137596970521270638[142] = 0.0;
   out_137596970521270638[143] = 0.0;
   out_137596970521270638[144] = 0.0;
   out_137596970521270638[145] = 0.0;
   out_137596970521270638[146] = 0.0;
   out_137596970521270638[147] = 0.0;
   out_137596970521270638[148] = 0.0;
   out_137596970521270638[149] = 0.0;
   out_137596970521270638[150] = 0.0;
   out_137596970521270638[151] = 0.0;
   out_137596970521270638[152] = 1.0;
   out_137596970521270638[153] = 0.0;
   out_137596970521270638[154] = 0.0;
   out_137596970521270638[155] = 0.0;
   out_137596970521270638[156] = 0.0;
   out_137596970521270638[157] = 0.0;
   out_137596970521270638[158] = 0.0;
   out_137596970521270638[159] = 0.0;
   out_137596970521270638[160] = 0.0;
   out_137596970521270638[161] = 0.0;
   out_137596970521270638[162] = 0.0;
   out_137596970521270638[163] = 0.0;
   out_137596970521270638[164] = 0.0;
   out_137596970521270638[165] = 0.0;
   out_137596970521270638[166] = 0.0;
   out_137596970521270638[167] = 0.0;
   out_137596970521270638[168] = 0.0;
   out_137596970521270638[169] = 0.0;
   out_137596970521270638[170] = 0.0;
   out_137596970521270638[171] = 1.0;
   out_137596970521270638[172] = 0.0;
   out_137596970521270638[173] = 0.0;
   out_137596970521270638[174] = 0.0;
   out_137596970521270638[175] = 0.0;
   out_137596970521270638[176] = 0.0;
   out_137596970521270638[177] = 0.0;
   out_137596970521270638[178] = 0.0;
   out_137596970521270638[179] = 0.0;
   out_137596970521270638[180] = 0.0;
   out_137596970521270638[181] = 0.0;
   out_137596970521270638[182] = 0.0;
   out_137596970521270638[183] = 0.0;
   out_137596970521270638[184] = 0.0;
   out_137596970521270638[185] = 0.0;
   out_137596970521270638[186] = 0.0;
   out_137596970521270638[187] = 0.0;
   out_137596970521270638[188] = 0.0;
   out_137596970521270638[189] = 0.0;
   out_137596970521270638[190] = 1.0;
   out_137596970521270638[191] = 0.0;
   out_137596970521270638[192] = 0.0;
   out_137596970521270638[193] = 0.0;
   out_137596970521270638[194] = 0.0;
   out_137596970521270638[195] = 0.0;
   out_137596970521270638[196] = 0.0;
   out_137596970521270638[197] = 0.0;
   out_137596970521270638[198] = 0.0;
   out_137596970521270638[199] = 0.0;
   out_137596970521270638[200] = 0.0;
   out_137596970521270638[201] = 0.0;
   out_137596970521270638[202] = 0.0;
   out_137596970521270638[203] = 0.0;
   out_137596970521270638[204] = 0.0;
   out_137596970521270638[205] = 0.0;
   out_137596970521270638[206] = 0.0;
   out_137596970521270638[207] = 0.0;
   out_137596970521270638[208] = 0.0;
   out_137596970521270638[209] = 1.0;
   out_137596970521270638[210] = 0.0;
   out_137596970521270638[211] = 0.0;
   out_137596970521270638[212] = 0.0;
   out_137596970521270638[213] = 0.0;
   out_137596970521270638[214] = 0.0;
   out_137596970521270638[215] = 0.0;
   out_137596970521270638[216] = 0.0;
   out_137596970521270638[217] = 0.0;
   out_137596970521270638[218] = 0.0;
   out_137596970521270638[219] = 0.0;
   out_137596970521270638[220] = 0.0;
   out_137596970521270638[221] = 0.0;
   out_137596970521270638[222] = 0.0;
   out_137596970521270638[223] = 0.0;
   out_137596970521270638[224] = 0.0;
   out_137596970521270638[225] = 0.0;
   out_137596970521270638[226] = 0.0;
   out_137596970521270638[227] = 0.0;
   out_137596970521270638[228] = 1.0;
   out_137596970521270638[229] = 0.0;
   out_137596970521270638[230] = 0.0;
   out_137596970521270638[231] = 0.0;
   out_137596970521270638[232] = 0.0;
   out_137596970521270638[233] = 0.0;
   out_137596970521270638[234] = 0.0;
   out_137596970521270638[235] = 0.0;
   out_137596970521270638[236] = 0.0;
   out_137596970521270638[237] = 0.0;
   out_137596970521270638[238] = 0.0;
   out_137596970521270638[239] = 0.0;
   out_137596970521270638[240] = 0.0;
   out_137596970521270638[241] = 0.0;
   out_137596970521270638[242] = 0.0;
   out_137596970521270638[243] = 0.0;
   out_137596970521270638[244] = 0.0;
   out_137596970521270638[245] = 0.0;
   out_137596970521270638[246] = 0.0;
   out_137596970521270638[247] = 1.0;
   out_137596970521270638[248] = 0.0;
   out_137596970521270638[249] = 0.0;
   out_137596970521270638[250] = 0.0;
   out_137596970521270638[251] = 0.0;
   out_137596970521270638[252] = 0.0;
   out_137596970521270638[253] = 0.0;
   out_137596970521270638[254] = 0.0;
   out_137596970521270638[255] = 0.0;
   out_137596970521270638[256] = 0.0;
   out_137596970521270638[257] = 0.0;
   out_137596970521270638[258] = 0.0;
   out_137596970521270638[259] = 0.0;
   out_137596970521270638[260] = 0.0;
   out_137596970521270638[261] = 0.0;
   out_137596970521270638[262] = 0.0;
   out_137596970521270638[263] = 0.0;
   out_137596970521270638[264] = 0.0;
   out_137596970521270638[265] = 0.0;
   out_137596970521270638[266] = 1.0;
   out_137596970521270638[267] = 0.0;
   out_137596970521270638[268] = 0.0;
   out_137596970521270638[269] = 0.0;
   out_137596970521270638[270] = 0.0;
   out_137596970521270638[271] = 0.0;
   out_137596970521270638[272] = 0.0;
   out_137596970521270638[273] = 0.0;
   out_137596970521270638[274] = 0.0;
   out_137596970521270638[275] = 0.0;
   out_137596970521270638[276] = 0.0;
   out_137596970521270638[277] = 0.0;
   out_137596970521270638[278] = 0.0;
   out_137596970521270638[279] = 0.0;
   out_137596970521270638[280] = 0.0;
   out_137596970521270638[281] = 0.0;
   out_137596970521270638[282] = 0.0;
   out_137596970521270638[283] = 0.0;
   out_137596970521270638[284] = 0.0;
   out_137596970521270638[285] = 1.0;
   out_137596970521270638[286] = 0.0;
   out_137596970521270638[287] = 0.0;
   out_137596970521270638[288] = 0.0;
   out_137596970521270638[289] = 0.0;
   out_137596970521270638[290] = 0.0;
   out_137596970521270638[291] = 0.0;
   out_137596970521270638[292] = 0.0;
   out_137596970521270638[293] = 0.0;
   out_137596970521270638[294] = 0.0;
   out_137596970521270638[295] = 0.0;
   out_137596970521270638[296] = 0.0;
   out_137596970521270638[297] = 0.0;
   out_137596970521270638[298] = 0.0;
   out_137596970521270638[299] = 0.0;
   out_137596970521270638[300] = 0.0;
   out_137596970521270638[301] = 0.0;
   out_137596970521270638[302] = 0.0;
   out_137596970521270638[303] = 0.0;
   out_137596970521270638[304] = 1.0;
   out_137596970521270638[305] = 0.0;
   out_137596970521270638[306] = 0.0;
   out_137596970521270638[307] = 0.0;
   out_137596970521270638[308] = 0.0;
   out_137596970521270638[309] = 0.0;
   out_137596970521270638[310] = 0.0;
   out_137596970521270638[311] = 0.0;
   out_137596970521270638[312] = 0.0;
   out_137596970521270638[313] = 0.0;
   out_137596970521270638[314] = 0.0;
   out_137596970521270638[315] = 0.0;
   out_137596970521270638[316] = 0.0;
   out_137596970521270638[317] = 0.0;
   out_137596970521270638[318] = 0.0;
   out_137596970521270638[319] = 0.0;
   out_137596970521270638[320] = 0.0;
   out_137596970521270638[321] = 0.0;
   out_137596970521270638[322] = 0.0;
   out_137596970521270638[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_693577350360527509) {
   out_693577350360527509[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_693577350360527509[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_693577350360527509[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_693577350360527509[3] = dt*state[12] + state[3];
   out_693577350360527509[4] = dt*state[13] + state[4];
   out_693577350360527509[5] = dt*state[14] + state[5];
   out_693577350360527509[6] = state[6];
   out_693577350360527509[7] = state[7];
   out_693577350360527509[8] = state[8];
   out_693577350360527509[9] = state[9];
   out_693577350360527509[10] = state[10];
   out_693577350360527509[11] = state[11];
   out_693577350360527509[12] = state[12];
   out_693577350360527509[13] = state[13];
   out_693577350360527509[14] = state[14];
   out_693577350360527509[15] = state[15];
   out_693577350360527509[16] = state[16];
   out_693577350360527509[17] = state[17];
}
void F_fun(double *state, double dt, double *out_3967048946828178725) {
   out_3967048946828178725[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3967048946828178725[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3967048946828178725[2] = 0;
   out_3967048946828178725[3] = 0;
   out_3967048946828178725[4] = 0;
   out_3967048946828178725[5] = 0;
   out_3967048946828178725[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3967048946828178725[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3967048946828178725[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3967048946828178725[9] = 0;
   out_3967048946828178725[10] = 0;
   out_3967048946828178725[11] = 0;
   out_3967048946828178725[12] = 0;
   out_3967048946828178725[13] = 0;
   out_3967048946828178725[14] = 0;
   out_3967048946828178725[15] = 0;
   out_3967048946828178725[16] = 0;
   out_3967048946828178725[17] = 0;
   out_3967048946828178725[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3967048946828178725[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3967048946828178725[20] = 0;
   out_3967048946828178725[21] = 0;
   out_3967048946828178725[22] = 0;
   out_3967048946828178725[23] = 0;
   out_3967048946828178725[24] = 0;
   out_3967048946828178725[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3967048946828178725[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3967048946828178725[27] = 0;
   out_3967048946828178725[28] = 0;
   out_3967048946828178725[29] = 0;
   out_3967048946828178725[30] = 0;
   out_3967048946828178725[31] = 0;
   out_3967048946828178725[32] = 0;
   out_3967048946828178725[33] = 0;
   out_3967048946828178725[34] = 0;
   out_3967048946828178725[35] = 0;
   out_3967048946828178725[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3967048946828178725[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3967048946828178725[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3967048946828178725[39] = 0;
   out_3967048946828178725[40] = 0;
   out_3967048946828178725[41] = 0;
   out_3967048946828178725[42] = 0;
   out_3967048946828178725[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3967048946828178725[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3967048946828178725[45] = 0;
   out_3967048946828178725[46] = 0;
   out_3967048946828178725[47] = 0;
   out_3967048946828178725[48] = 0;
   out_3967048946828178725[49] = 0;
   out_3967048946828178725[50] = 0;
   out_3967048946828178725[51] = 0;
   out_3967048946828178725[52] = 0;
   out_3967048946828178725[53] = 0;
   out_3967048946828178725[54] = 0;
   out_3967048946828178725[55] = 0;
   out_3967048946828178725[56] = 0;
   out_3967048946828178725[57] = 1;
   out_3967048946828178725[58] = 0;
   out_3967048946828178725[59] = 0;
   out_3967048946828178725[60] = 0;
   out_3967048946828178725[61] = 0;
   out_3967048946828178725[62] = 0;
   out_3967048946828178725[63] = 0;
   out_3967048946828178725[64] = 0;
   out_3967048946828178725[65] = 0;
   out_3967048946828178725[66] = dt;
   out_3967048946828178725[67] = 0;
   out_3967048946828178725[68] = 0;
   out_3967048946828178725[69] = 0;
   out_3967048946828178725[70] = 0;
   out_3967048946828178725[71] = 0;
   out_3967048946828178725[72] = 0;
   out_3967048946828178725[73] = 0;
   out_3967048946828178725[74] = 0;
   out_3967048946828178725[75] = 0;
   out_3967048946828178725[76] = 1;
   out_3967048946828178725[77] = 0;
   out_3967048946828178725[78] = 0;
   out_3967048946828178725[79] = 0;
   out_3967048946828178725[80] = 0;
   out_3967048946828178725[81] = 0;
   out_3967048946828178725[82] = 0;
   out_3967048946828178725[83] = 0;
   out_3967048946828178725[84] = 0;
   out_3967048946828178725[85] = dt;
   out_3967048946828178725[86] = 0;
   out_3967048946828178725[87] = 0;
   out_3967048946828178725[88] = 0;
   out_3967048946828178725[89] = 0;
   out_3967048946828178725[90] = 0;
   out_3967048946828178725[91] = 0;
   out_3967048946828178725[92] = 0;
   out_3967048946828178725[93] = 0;
   out_3967048946828178725[94] = 0;
   out_3967048946828178725[95] = 1;
   out_3967048946828178725[96] = 0;
   out_3967048946828178725[97] = 0;
   out_3967048946828178725[98] = 0;
   out_3967048946828178725[99] = 0;
   out_3967048946828178725[100] = 0;
   out_3967048946828178725[101] = 0;
   out_3967048946828178725[102] = 0;
   out_3967048946828178725[103] = 0;
   out_3967048946828178725[104] = dt;
   out_3967048946828178725[105] = 0;
   out_3967048946828178725[106] = 0;
   out_3967048946828178725[107] = 0;
   out_3967048946828178725[108] = 0;
   out_3967048946828178725[109] = 0;
   out_3967048946828178725[110] = 0;
   out_3967048946828178725[111] = 0;
   out_3967048946828178725[112] = 0;
   out_3967048946828178725[113] = 0;
   out_3967048946828178725[114] = 1;
   out_3967048946828178725[115] = 0;
   out_3967048946828178725[116] = 0;
   out_3967048946828178725[117] = 0;
   out_3967048946828178725[118] = 0;
   out_3967048946828178725[119] = 0;
   out_3967048946828178725[120] = 0;
   out_3967048946828178725[121] = 0;
   out_3967048946828178725[122] = 0;
   out_3967048946828178725[123] = 0;
   out_3967048946828178725[124] = 0;
   out_3967048946828178725[125] = 0;
   out_3967048946828178725[126] = 0;
   out_3967048946828178725[127] = 0;
   out_3967048946828178725[128] = 0;
   out_3967048946828178725[129] = 0;
   out_3967048946828178725[130] = 0;
   out_3967048946828178725[131] = 0;
   out_3967048946828178725[132] = 0;
   out_3967048946828178725[133] = 1;
   out_3967048946828178725[134] = 0;
   out_3967048946828178725[135] = 0;
   out_3967048946828178725[136] = 0;
   out_3967048946828178725[137] = 0;
   out_3967048946828178725[138] = 0;
   out_3967048946828178725[139] = 0;
   out_3967048946828178725[140] = 0;
   out_3967048946828178725[141] = 0;
   out_3967048946828178725[142] = 0;
   out_3967048946828178725[143] = 0;
   out_3967048946828178725[144] = 0;
   out_3967048946828178725[145] = 0;
   out_3967048946828178725[146] = 0;
   out_3967048946828178725[147] = 0;
   out_3967048946828178725[148] = 0;
   out_3967048946828178725[149] = 0;
   out_3967048946828178725[150] = 0;
   out_3967048946828178725[151] = 0;
   out_3967048946828178725[152] = 1;
   out_3967048946828178725[153] = 0;
   out_3967048946828178725[154] = 0;
   out_3967048946828178725[155] = 0;
   out_3967048946828178725[156] = 0;
   out_3967048946828178725[157] = 0;
   out_3967048946828178725[158] = 0;
   out_3967048946828178725[159] = 0;
   out_3967048946828178725[160] = 0;
   out_3967048946828178725[161] = 0;
   out_3967048946828178725[162] = 0;
   out_3967048946828178725[163] = 0;
   out_3967048946828178725[164] = 0;
   out_3967048946828178725[165] = 0;
   out_3967048946828178725[166] = 0;
   out_3967048946828178725[167] = 0;
   out_3967048946828178725[168] = 0;
   out_3967048946828178725[169] = 0;
   out_3967048946828178725[170] = 0;
   out_3967048946828178725[171] = 1;
   out_3967048946828178725[172] = 0;
   out_3967048946828178725[173] = 0;
   out_3967048946828178725[174] = 0;
   out_3967048946828178725[175] = 0;
   out_3967048946828178725[176] = 0;
   out_3967048946828178725[177] = 0;
   out_3967048946828178725[178] = 0;
   out_3967048946828178725[179] = 0;
   out_3967048946828178725[180] = 0;
   out_3967048946828178725[181] = 0;
   out_3967048946828178725[182] = 0;
   out_3967048946828178725[183] = 0;
   out_3967048946828178725[184] = 0;
   out_3967048946828178725[185] = 0;
   out_3967048946828178725[186] = 0;
   out_3967048946828178725[187] = 0;
   out_3967048946828178725[188] = 0;
   out_3967048946828178725[189] = 0;
   out_3967048946828178725[190] = 1;
   out_3967048946828178725[191] = 0;
   out_3967048946828178725[192] = 0;
   out_3967048946828178725[193] = 0;
   out_3967048946828178725[194] = 0;
   out_3967048946828178725[195] = 0;
   out_3967048946828178725[196] = 0;
   out_3967048946828178725[197] = 0;
   out_3967048946828178725[198] = 0;
   out_3967048946828178725[199] = 0;
   out_3967048946828178725[200] = 0;
   out_3967048946828178725[201] = 0;
   out_3967048946828178725[202] = 0;
   out_3967048946828178725[203] = 0;
   out_3967048946828178725[204] = 0;
   out_3967048946828178725[205] = 0;
   out_3967048946828178725[206] = 0;
   out_3967048946828178725[207] = 0;
   out_3967048946828178725[208] = 0;
   out_3967048946828178725[209] = 1;
   out_3967048946828178725[210] = 0;
   out_3967048946828178725[211] = 0;
   out_3967048946828178725[212] = 0;
   out_3967048946828178725[213] = 0;
   out_3967048946828178725[214] = 0;
   out_3967048946828178725[215] = 0;
   out_3967048946828178725[216] = 0;
   out_3967048946828178725[217] = 0;
   out_3967048946828178725[218] = 0;
   out_3967048946828178725[219] = 0;
   out_3967048946828178725[220] = 0;
   out_3967048946828178725[221] = 0;
   out_3967048946828178725[222] = 0;
   out_3967048946828178725[223] = 0;
   out_3967048946828178725[224] = 0;
   out_3967048946828178725[225] = 0;
   out_3967048946828178725[226] = 0;
   out_3967048946828178725[227] = 0;
   out_3967048946828178725[228] = 1;
   out_3967048946828178725[229] = 0;
   out_3967048946828178725[230] = 0;
   out_3967048946828178725[231] = 0;
   out_3967048946828178725[232] = 0;
   out_3967048946828178725[233] = 0;
   out_3967048946828178725[234] = 0;
   out_3967048946828178725[235] = 0;
   out_3967048946828178725[236] = 0;
   out_3967048946828178725[237] = 0;
   out_3967048946828178725[238] = 0;
   out_3967048946828178725[239] = 0;
   out_3967048946828178725[240] = 0;
   out_3967048946828178725[241] = 0;
   out_3967048946828178725[242] = 0;
   out_3967048946828178725[243] = 0;
   out_3967048946828178725[244] = 0;
   out_3967048946828178725[245] = 0;
   out_3967048946828178725[246] = 0;
   out_3967048946828178725[247] = 1;
   out_3967048946828178725[248] = 0;
   out_3967048946828178725[249] = 0;
   out_3967048946828178725[250] = 0;
   out_3967048946828178725[251] = 0;
   out_3967048946828178725[252] = 0;
   out_3967048946828178725[253] = 0;
   out_3967048946828178725[254] = 0;
   out_3967048946828178725[255] = 0;
   out_3967048946828178725[256] = 0;
   out_3967048946828178725[257] = 0;
   out_3967048946828178725[258] = 0;
   out_3967048946828178725[259] = 0;
   out_3967048946828178725[260] = 0;
   out_3967048946828178725[261] = 0;
   out_3967048946828178725[262] = 0;
   out_3967048946828178725[263] = 0;
   out_3967048946828178725[264] = 0;
   out_3967048946828178725[265] = 0;
   out_3967048946828178725[266] = 1;
   out_3967048946828178725[267] = 0;
   out_3967048946828178725[268] = 0;
   out_3967048946828178725[269] = 0;
   out_3967048946828178725[270] = 0;
   out_3967048946828178725[271] = 0;
   out_3967048946828178725[272] = 0;
   out_3967048946828178725[273] = 0;
   out_3967048946828178725[274] = 0;
   out_3967048946828178725[275] = 0;
   out_3967048946828178725[276] = 0;
   out_3967048946828178725[277] = 0;
   out_3967048946828178725[278] = 0;
   out_3967048946828178725[279] = 0;
   out_3967048946828178725[280] = 0;
   out_3967048946828178725[281] = 0;
   out_3967048946828178725[282] = 0;
   out_3967048946828178725[283] = 0;
   out_3967048946828178725[284] = 0;
   out_3967048946828178725[285] = 1;
   out_3967048946828178725[286] = 0;
   out_3967048946828178725[287] = 0;
   out_3967048946828178725[288] = 0;
   out_3967048946828178725[289] = 0;
   out_3967048946828178725[290] = 0;
   out_3967048946828178725[291] = 0;
   out_3967048946828178725[292] = 0;
   out_3967048946828178725[293] = 0;
   out_3967048946828178725[294] = 0;
   out_3967048946828178725[295] = 0;
   out_3967048946828178725[296] = 0;
   out_3967048946828178725[297] = 0;
   out_3967048946828178725[298] = 0;
   out_3967048946828178725[299] = 0;
   out_3967048946828178725[300] = 0;
   out_3967048946828178725[301] = 0;
   out_3967048946828178725[302] = 0;
   out_3967048946828178725[303] = 0;
   out_3967048946828178725[304] = 1;
   out_3967048946828178725[305] = 0;
   out_3967048946828178725[306] = 0;
   out_3967048946828178725[307] = 0;
   out_3967048946828178725[308] = 0;
   out_3967048946828178725[309] = 0;
   out_3967048946828178725[310] = 0;
   out_3967048946828178725[311] = 0;
   out_3967048946828178725[312] = 0;
   out_3967048946828178725[313] = 0;
   out_3967048946828178725[314] = 0;
   out_3967048946828178725[315] = 0;
   out_3967048946828178725[316] = 0;
   out_3967048946828178725[317] = 0;
   out_3967048946828178725[318] = 0;
   out_3967048946828178725[319] = 0;
   out_3967048946828178725[320] = 0;
   out_3967048946828178725[321] = 0;
   out_3967048946828178725[322] = 0;
   out_3967048946828178725[323] = 1;
}
void h_4(double *state, double *unused, double *out_3277550802186711960) {
   out_3277550802186711960[0] = state[6] + state[9];
   out_3277550802186711960[1] = state[7] + state[10];
   out_3277550802186711960[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_1060350511361627466) {
   out_1060350511361627466[0] = 0;
   out_1060350511361627466[1] = 0;
   out_1060350511361627466[2] = 0;
   out_1060350511361627466[3] = 0;
   out_1060350511361627466[4] = 0;
   out_1060350511361627466[5] = 0;
   out_1060350511361627466[6] = 1;
   out_1060350511361627466[7] = 0;
   out_1060350511361627466[8] = 0;
   out_1060350511361627466[9] = 1;
   out_1060350511361627466[10] = 0;
   out_1060350511361627466[11] = 0;
   out_1060350511361627466[12] = 0;
   out_1060350511361627466[13] = 0;
   out_1060350511361627466[14] = 0;
   out_1060350511361627466[15] = 0;
   out_1060350511361627466[16] = 0;
   out_1060350511361627466[17] = 0;
   out_1060350511361627466[18] = 0;
   out_1060350511361627466[19] = 0;
   out_1060350511361627466[20] = 0;
   out_1060350511361627466[21] = 0;
   out_1060350511361627466[22] = 0;
   out_1060350511361627466[23] = 0;
   out_1060350511361627466[24] = 0;
   out_1060350511361627466[25] = 1;
   out_1060350511361627466[26] = 0;
   out_1060350511361627466[27] = 0;
   out_1060350511361627466[28] = 1;
   out_1060350511361627466[29] = 0;
   out_1060350511361627466[30] = 0;
   out_1060350511361627466[31] = 0;
   out_1060350511361627466[32] = 0;
   out_1060350511361627466[33] = 0;
   out_1060350511361627466[34] = 0;
   out_1060350511361627466[35] = 0;
   out_1060350511361627466[36] = 0;
   out_1060350511361627466[37] = 0;
   out_1060350511361627466[38] = 0;
   out_1060350511361627466[39] = 0;
   out_1060350511361627466[40] = 0;
   out_1060350511361627466[41] = 0;
   out_1060350511361627466[42] = 0;
   out_1060350511361627466[43] = 0;
   out_1060350511361627466[44] = 1;
   out_1060350511361627466[45] = 0;
   out_1060350511361627466[46] = 0;
   out_1060350511361627466[47] = 1;
   out_1060350511361627466[48] = 0;
   out_1060350511361627466[49] = 0;
   out_1060350511361627466[50] = 0;
   out_1060350511361627466[51] = 0;
   out_1060350511361627466[52] = 0;
   out_1060350511361627466[53] = 0;
}
void h_10(double *state, double *unused, double *out_3997755509253593549) {
   out_3997755509253593549[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_3997755509253593549[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_3997755509253593549[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_6207395453966315631) {
   out_6207395453966315631[0] = 0;
   out_6207395453966315631[1] = 9.8100000000000005*cos(state[1]);
   out_6207395453966315631[2] = 0;
   out_6207395453966315631[3] = 0;
   out_6207395453966315631[4] = -state[8];
   out_6207395453966315631[5] = state[7];
   out_6207395453966315631[6] = 0;
   out_6207395453966315631[7] = state[5];
   out_6207395453966315631[8] = -state[4];
   out_6207395453966315631[9] = 0;
   out_6207395453966315631[10] = 0;
   out_6207395453966315631[11] = 0;
   out_6207395453966315631[12] = 1;
   out_6207395453966315631[13] = 0;
   out_6207395453966315631[14] = 0;
   out_6207395453966315631[15] = 1;
   out_6207395453966315631[16] = 0;
   out_6207395453966315631[17] = 0;
   out_6207395453966315631[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_6207395453966315631[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_6207395453966315631[20] = 0;
   out_6207395453966315631[21] = state[8];
   out_6207395453966315631[22] = 0;
   out_6207395453966315631[23] = -state[6];
   out_6207395453966315631[24] = -state[5];
   out_6207395453966315631[25] = 0;
   out_6207395453966315631[26] = state[3];
   out_6207395453966315631[27] = 0;
   out_6207395453966315631[28] = 0;
   out_6207395453966315631[29] = 0;
   out_6207395453966315631[30] = 0;
   out_6207395453966315631[31] = 1;
   out_6207395453966315631[32] = 0;
   out_6207395453966315631[33] = 0;
   out_6207395453966315631[34] = 1;
   out_6207395453966315631[35] = 0;
   out_6207395453966315631[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_6207395453966315631[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_6207395453966315631[38] = 0;
   out_6207395453966315631[39] = -state[7];
   out_6207395453966315631[40] = state[6];
   out_6207395453966315631[41] = 0;
   out_6207395453966315631[42] = state[4];
   out_6207395453966315631[43] = -state[3];
   out_6207395453966315631[44] = 0;
   out_6207395453966315631[45] = 0;
   out_6207395453966315631[46] = 0;
   out_6207395453966315631[47] = 0;
   out_6207395453966315631[48] = 0;
   out_6207395453966315631[49] = 0;
   out_6207395453966315631[50] = 1;
   out_6207395453966315631[51] = 0;
   out_6207395453966315631[52] = 0;
   out_6207395453966315631[53] = 1;
}
void h_13(double *state, double *unused, double *out_2097277121728697303) {
   out_2097277121728697303[0] = state[3];
   out_2097277121728697303[1] = state[4];
   out_2097277121728697303[2] = state[5];
}
void H_13(double *state, double *unused, double *out_4272624336693960267) {
   out_4272624336693960267[0] = 0;
   out_4272624336693960267[1] = 0;
   out_4272624336693960267[2] = 0;
   out_4272624336693960267[3] = 1;
   out_4272624336693960267[4] = 0;
   out_4272624336693960267[5] = 0;
   out_4272624336693960267[6] = 0;
   out_4272624336693960267[7] = 0;
   out_4272624336693960267[8] = 0;
   out_4272624336693960267[9] = 0;
   out_4272624336693960267[10] = 0;
   out_4272624336693960267[11] = 0;
   out_4272624336693960267[12] = 0;
   out_4272624336693960267[13] = 0;
   out_4272624336693960267[14] = 0;
   out_4272624336693960267[15] = 0;
   out_4272624336693960267[16] = 0;
   out_4272624336693960267[17] = 0;
   out_4272624336693960267[18] = 0;
   out_4272624336693960267[19] = 0;
   out_4272624336693960267[20] = 0;
   out_4272624336693960267[21] = 0;
   out_4272624336693960267[22] = 1;
   out_4272624336693960267[23] = 0;
   out_4272624336693960267[24] = 0;
   out_4272624336693960267[25] = 0;
   out_4272624336693960267[26] = 0;
   out_4272624336693960267[27] = 0;
   out_4272624336693960267[28] = 0;
   out_4272624336693960267[29] = 0;
   out_4272624336693960267[30] = 0;
   out_4272624336693960267[31] = 0;
   out_4272624336693960267[32] = 0;
   out_4272624336693960267[33] = 0;
   out_4272624336693960267[34] = 0;
   out_4272624336693960267[35] = 0;
   out_4272624336693960267[36] = 0;
   out_4272624336693960267[37] = 0;
   out_4272624336693960267[38] = 0;
   out_4272624336693960267[39] = 0;
   out_4272624336693960267[40] = 0;
   out_4272624336693960267[41] = 1;
   out_4272624336693960267[42] = 0;
   out_4272624336693960267[43] = 0;
   out_4272624336693960267[44] = 0;
   out_4272624336693960267[45] = 0;
   out_4272624336693960267[46] = 0;
   out_4272624336693960267[47] = 0;
   out_4272624336693960267[48] = 0;
   out_4272624336693960267[49] = 0;
   out_4272624336693960267[50] = 0;
   out_4272624336693960267[51] = 0;
   out_4272624336693960267[52] = 0;
   out_4272624336693960267[53] = 0;
}
void h_14(double *state, double *unused, double *out_8883280188066060151) {
   out_8883280188066060151[0] = state[6];
   out_8883280188066060151[1] = state[7];
   out_8883280188066060151[2] = state[8];
}
void H_14(double *state, double *unused, double *out_5023591367701111995) {
   out_5023591367701111995[0] = 0;
   out_5023591367701111995[1] = 0;
   out_5023591367701111995[2] = 0;
   out_5023591367701111995[3] = 0;
   out_5023591367701111995[4] = 0;
   out_5023591367701111995[5] = 0;
   out_5023591367701111995[6] = 1;
   out_5023591367701111995[7] = 0;
   out_5023591367701111995[8] = 0;
   out_5023591367701111995[9] = 0;
   out_5023591367701111995[10] = 0;
   out_5023591367701111995[11] = 0;
   out_5023591367701111995[12] = 0;
   out_5023591367701111995[13] = 0;
   out_5023591367701111995[14] = 0;
   out_5023591367701111995[15] = 0;
   out_5023591367701111995[16] = 0;
   out_5023591367701111995[17] = 0;
   out_5023591367701111995[18] = 0;
   out_5023591367701111995[19] = 0;
   out_5023591367701111995[20] = 0;
   out_5023591367701111995[21] = 0;
   out_5023591367701111995[22] = 0;
   out_5023591367701111995[23] = 0;
   out_5023591367701111995[24] = 0;
   out_5023591367701111995[25] = 1;
   out_5023591367701111995[26] = 0;
   out_5023591367701111995[27] = 0;
   out_5023591367701111995[28] = 0;
   out_5023591367701111995[29] = 0;
   out_5023591367701111995[30] = 0;
   out_5023591367701111995[31] = 0;
   out_5023591367701111995[32] = 0;
   out_5023591367701111995[33] = 0;
   out_5023591367701111995[34] = 0;
   out_5023591367701111995[35] = 0;
   out_5023591367701111995[36] = 0;
   out_5023591367701111995[37] = 0;
   out_5023591367701111995[38] = 0;
   out_5023591367701111995[39] = 0;
   out_5023591367701111995[40] = 0;
   out_5023591367701111995[41] = 0;
   out_5023591367701111995[42] = 0;
   out_5023591367701111995[43] = 0;
   out_5023591367701111995[44] = 1;
   out_5023591367701111995[45] = 0;
   out_5023591367701111995[46] = 0;
   out_5023591367701111995[47] = 0;
   out_5023591367701111995[48] = 0;
   out_5023591367701111995[49] = 0;
   out_5023591367701111995[50] = 0;
   out_5023591367701111995[51] = 0;
   out_5023591367701111995[52] = 0;
   out_5023591367701111995[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_2021445146392856714) {
  err_fun(nom_x, delta_x, out_2021445146392856714);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_2650220839536158757) {
  inv_err_fun(nom_x, true_x, out_2650220839536158757);
}
void pose_H_mod_fun(double *state, double *out_137596970521270638) {
  H_mod_fun(state, out_137596970521270638);
}
void pose_f_fun(double *state, double dt, double *out_693577350360527509) {
  f_fun(state,  dt, out_693577350360527509);
}
void pose_F_fun(double *state, double dt, double *out_3967048946828178725) {
  F_fun(state,  dt, out_3967048946828178725);
}
void pose_h_4(double *state, double *unused, double *out_3277550802186711960) {
  h_4(state, unused, out_3277550802186711960);
}
void pose_H_4(double *state, double *unused, double *out_1060350511361627466) {
  H_4(state, unused, out_1060350511361627466);
}
void pose_h_10(double *state, double *unused, double *out_3997755509253593549) {
  h_10(state, unused, out_3997755509253593549);
}
void pose_H_10(double *state, double *unused, double *out_6207395453966315631) {
  H_10(state, unused, out_6207395453966315631);
}
void pose_h_13(double *state, double *unused, double *out_2097277121728697303) {
  h_13(state, unused, out_2097277121728697303);
}
void pose_H_13(double *state, double *unused, double *out_4272624336693960267) {
  H_13(state, unused, out_4272624336693960267);
}
void pose_h_14(double *state, double *unused, double *out_8883280188066060151) {
  h_14(state, unused, out_8883280188066060151);
}
void pose_H_14(double *state, double *unused, double *out_5023591367701111995) {
  H_14(state, unused, out_5023591367701111995);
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
