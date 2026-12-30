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
void err_fun(double *nom_x, double *delta_x, double *out_8355019928418992448) {
   out_8355019928418992448[0] = delta_x[0] + nom_x[0];
   out_8355019928418992448[1] = delta_x[1] + nom_x[1];
   out_8355019928418992448[2] = delta_x[2] + nom_x[2];
   out_8355019928418992448[3] = delta_x[3] + nom_x[3];
   out_8355019928418992448[4] = delta_x[4] + nom_x[4];
   out_8355019928418992448[5] = delta_x[5] + nom_x[5];
   out_8355019928418992448[6] = delta_x[6] + nom_x[6];
   out_8355019928418992448[7] = delta_x[7] + nom_x[7];
   out_8355019928418992448[8] = delta_x[8] + nom_x[8];
   out_8355019928418992448[9] = delta_x[9] + nom_x[9];
   out_8355019928418992448[10] = delta_x[10] + nom_x[10];
   out_8355019928418992448[11] = delta_x[11] + nom_x[11];
   out_8355019928418992448[12] = delta_x[12] + nom_x[12];
   out_8355019928418992448[13] = delta_x[13] + nom_x[13];
   out_8355019928418992448[14] = delta_x[14] + nom_x[14];
   out_8355019928418992448[15] = delta_x[15] + nom_x[15];
   out_8355019928418992448[16] = delta_x[16] + nom_x[16];
   out_8355019928418992448[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_7146860090573368202) {
   out_7146860090573368202[0] = -nom_x[0] + true_x[0];
   out_7146860090573368202[1] = -nom_x[1] + true_x[1];
   out_7146860090573368202[2] = -nom_x[2] + true_x[2];
   out_7146860090573368202[3] = -nom_x[3] + true_x[3];
   out_7146860090573368202[4] = -nom_x[4] + true_x[4];
   out_7146860090573368202[5] = -nom_x[5] + true_x[5];
   out_7146860090573368202[6] = -nom_x[6] + true_x[6];
   out_7146860090573368202[7] = -nom_x[7] + true_x[7];
   out_7146860090573368202[8] = -nom_x[8] + true_x[8];
   out_7146860090573368202[9] = -nom_x[9] + true_x[9];
   out_7146860090573368202[10] = -nom_x[10] + true_x[10];
   out_7146860090573368202[11] = -nom_x[11] + true_x[11];
   out_7146860090573368202[12] = -nom_x[12] + true_x[12];
   out_7146860090573368202[13] = -nom_x[13] + true_x[13];
   out_7146860090573368202[14] = -nom_x[14] + true_x[14];
   out_7146860090573368202[15] = -nom_x[15] + true_x[15];
   out_7146860090573368202[16] = -nom_x[16] + true_x[16];
   out_7146860090573368202[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_1603517642333887179) {
   out_1603517642333887179[0] = 1.0;
   out_1603517642333887179[1] = 0.0;
   out_1603517642333887179[2] = 0.0;
   out_1603517642333887179[3] = 0.0;
   out_1603517642333887179[4] = 0.0;
   out_1603517642333887179[5] = 0.0;
   out_1603517642333887179[6] = 0.0;
   out_1603517642333887179[7] = 0.0;
   out_1603517642333887179[8] = 0.0;
   out_1603517642333887179[9] = 0.0;
   out_1603517642333887179[10] = 0.0;
   out_1603517642333887179[11] = 0.0;
   out_1603517642333887179[12] = 0.0;
   out_1603517642333887179[13] = 0.0;
   out_1603517642333887179[14] = 0.0;
   out_1603517642333887179[15] = 0.0;
   out_1603517642333887179[16] = 0.0;
   out_1603517642333887179[17] = 0.0;
   out_1603517642333887179[18] = 0.0;
   out_1603517642333887179[19] = 1.0;
   out_1603517642333887179[20] = 0.0;
   out_1603517642333887179[21] = 0.0;
   out_1603517642333887179[22] = 0.0;
   out_1603517642333887179[23] = 0.0;
   out_1603517642333887179[24] = 0.0;
   out_1603517642333887179[25] = 0.0;
   out_1603517642333887179[26] = 0.0;
   out_1603517642333887179[27] = 0.0;
   out_1603517642333887179[28] = 0.0;
   out_1603517642333887179[29] = 0.0;
   out_1603517642333887179[30] = 0.0;
   out_1603517642333887179[31] = 0.0;
   out_1603517642333887179[32] = 0.0;
   out_1603517642333887179[33] = 0.0;
   out_1603517642333887179[34] = 0.0;
   out_1603517642333887179[35] = 0.0;
   out_1603517642333887179[36] = 0.0;
   out_1603517642333887179[37] = 0.0;
   out_1603517642333887179[38] = 1.0;
   out_1603517642333887179[39] = 0.0;
   out_1603517642333887179[40] = 0.0;
   out_1603517642333887179[41] = 0.0;
   out_1603517642333887179[42] = 0.0;
   out_1603517642333887179[43] = 0.0;
   out_1603517642333887179[44] = 0.0;
   out_1603517642333887179[45] = 0.0;
   out_1603517642333887179[46] = 0.0;
   out_1603517642333887179[47] = 0.0;
   out_1603517642333887179[48] = 0.0;
   out_1603517642333887179[49] = 0.0;
   out_1603517642333887179[50] = 0.0;
   out_1603517642333887179[51] = 0.0;
   out_1603517642333887179[52] = 0.0;
   out_1603517642333887179[53] = 0.0;
   out_1603517642333887179[54] = 0.0;
   out_1603517642333887179[55] = 0.0;
   out_1603517642333887179[56] = 0.0;
   out_1603517642333887179[57] = 1.0;
   out_1603517642333887179[58] = 0.0;
   out_1603517642333887179[59] = 0.0;
   out_1603517642333887179[60] = 0.0;
   out_1603517642333887179[61] = 0.0;
   out_1603517642333887179[62] = 0.0;
   out_1603517642333887179[63] = 0.0;
   out_1603517642333887179[64] = 0.0;
   out_1603517642333887179[65] = 0.0;
   out_1603517642333887179[66] = 0.0;
   out_1603517642333887179[67] = 0.0;
   out_1603517642333887179[68] = 0.0;
   out_1603517642333887179[69] = 0.0;
   out_1603517642333887179[70] = 0.0;
   out_1603517642333887179[71] = 0.0;
   out_1603517642333887179[72] = 0.0;
   out_1603517642333887179[73] = 0.0;
   out_1603517642333887179[74] = 0.0;
   out_1603517642333887179[75] = 0.0;
   out_1603517642333887179[76] = 1.0;
   out_1603517642333887179[77] = 0.0;
   out_1603517642333887179[78] = 0.0;
   out_1603517642333887179[79] = 0.0;
   out_1603517642333887179[80] = 0.0;
   out_1603517642333887179[81] = 0.0;
   out_1603517642333887179[82] = 0.0;
   out_1603517642333887179[83] = 0.0;
   out_1603517642333887179[84] = 0.0;
   out_1603517642333887179[85] = 0.0;
   out_1603517642333887179[86] = 0.0;
   out_1603517642333887179[87] = 0.0;
   out_1603517642333887179[88] = 0.0;
   out_1603517642333887179[89] = 0.0;
   out_1603517642333887179[90] = 0.0;
   out_1603517642333887179[91] = 0.0;
   out_1603517642333887179[92] = 0.0;
   out_1603517642333887179[93] = 0.0;
   out_1603517642333887179[94] = 0.0;
   out_1603517642333887179[95] = 1.0;
   out_1603517642333887179[96] = 0.0;
   out_1603517642333887179[97] = 0.0;
   out_1603517642333887179[98] = 0.0;
   out_1603517642333887179[99] = 0.0;
   out_1603517642333887179[100] = 0.0;
   out_1603517642333887179[101] = 0.0;
   out_1603517642333887179[102] = 0.0;
   out_1603517642333887179[103] = 0.0;
   out_1603517642333887179[104] = 0.0;
   out_1603517642333887179[105] = 0.0;
   out_1603517642333887179[106] = 0.0;
   out_1603517642333887179[107] = 0.0;
   out_1603517642333887179[108] = 0.0;
   out_1603517642333887179[109] = 0.0;
   out_1603517642333887179[110] = 0.0;
   out_1603517642333887179[111] = 0.0;
   out_1603517642333887179[112] = 0.0;
   out_1603517642333887179[113] = 0.0;
   out_1603517642333887179[114] = 1.0;
   out_1603517642333887179[115] = 0.0;
   out_1603517642333887179[116] = 0.0;
   out_1603517642333887179[117] = 0.0;
   out_1603517642333887179[118] = 0.0;
   out_1603517642333887179[119] = 0.0;
   out_1603517642333887179[120] = 0.0;
   out_1603517642333887179[121] = 0.0;
   out_1603517642333887179[122] = 0.0;
   out_1603517642333887179[123] = 0.0;
   out_1603517642333887179[124] = 0.0;
   out_1603517642333887179[125] = 0.0;
   out_1603517642333887179[126] = 0.0;
   out_1603517642333887179[127] = 0.0;
   out_1603517642333887179[128] = 0.0;
   out_1603517642333887179[129] = 0.0;
   out_1603517642333887179[130] = 0.0;
   out_1603517642333887179[131] = 0.0;
   out_1603517642333887179[132] = 0.0;
   out_1603517642333887179[133] = 1.0;
   out_1603517642333887179[134] = 0.0;
   out_1603517642333887179[135] = 0.0;
   out_1603517642333887179[136] = 0.0;
   out_1603517642333887179[137] = 0.0;
   out_1603517642333887179[138] = 0.0;
   out_1603517642333887179[139] = 0.0;
   out_1603517642333887179[140] = 0.0;
   out_1603517642333887179[141] = 0.0;
   out_1603517642333887179[142] = 0.0;
   out_1603517642333887179[143] = 0.0;
   out_1603517642333887179[144] = 0.0;
   out_1603517642333887179[145] = 0.0;
   out_1603517642333887179[146] = 0.0;
   out_1603517642333887179[147] = 0.0;
   out_1603517642333887179[148] = 0.0;
   out_1603517642333887179[149] = 0.0;
   out_1603517642333887179[150] = 0.0;
   out_1603517642333887179[151] = 0.0;
   out_1603517642333887179[152] = 1.0;
   out_1603517642333887179[153] = 0.0;
   out_1603517642333887179[154] = 0.0;
   out_1603517642333887179[155] = 0.0;
   out_1603517642333887179[156] = 0.0;
   out_1603517642333887179[157] = 0.0;
   out_1603517642333887179[158] = 0.0;
   out_1603517642333887179[159] = 0.0;
   out_1603517642333887179[160] = 0.0;
   out_1603517642333887179[161] = 0.0;
   out_1603517642333887179[162] = 0.0;
   out_1603517642333887179[163] = 0.0;
   out_1603517642333887179[164] = 0.0;
   out_1603517642333887179[165] = 0.0;
   out_1603517642333887179[166] = 0.0;
   out_1603517642333887179[167] = 0.0;
   out_1603517642333887179[168] = 0.0;
   out_1603517642333887179[169] = 0.0;
   out_1603517642333887179[170] = 0.0;
   out_1603517642333887179[171] = 1.0;
   out_1603517642333887179[172] = 0.0;
   out_1603517642333887179[173] = 0.0;
   out_1603517642333887179[174] = 0.0;
   out_1603517642333887179[175] = 0.0;
   out_1603517642333887179[176] = 0.0;
   out_1603517642333887179[177] = 0.0;
   out_1603517642333887179[178] = 0.0;
   out_1603517642333887179[179] = 0.0;
   out_1603517642333887179[180] = 0.0;
   out_1603517642333887179[181] = 0.0;
   out_1603517642333887179[182] = 0.0;
   out_1603517642333887179[183] = 0.0;
   out_1603517642333887179[184] = 0.0;
   out_1603517642333887179[185] = 0.0;
   out_1603517642333887179[186] = 0.0;
   out_1603517642333887179[187] = 0.0;
   out_1603517642333887179[188] = 0.0;
   out_1603517642333887179[189] = 0.0;
   out_1603517642333887179[190] = 1.0;
   out_1603517642333887179[191] = 0.0;
   out_1603517642333887179[192] = 0.0;
   out_1603517642333887179[193] = 0.0;
   out_1603517642333887179[194] = 0.0;
   out_1603517642333887179[195] = 0.0;
   out_1603517642333887179[196] = 0.0;
   out_1603517642333887179[197] = 0.0;
   out_1603517642333887179[198] = 0.0;
   out_1603517642333887179[199] = 0.0;
   out_1603517642333887179[200] = 0.0;
   out_1603517642333887179[201] = 0.0;
   out_1603517642333887179[202] = 0.0;
   out_1603517642333887179[203] = 0.0;
   out_1603517642333887179[204] = 0.0;
   out_1603517642333887179[205] = 0.0;
   out_1603517642333887179[206] = 0.0;
   out_1603517642333887179[207] = 0.0;
   out_1603517642333887179[208] = 0.0;
   out_1603517642333887179[209] = 1.0;
   out_1603517642333887179[210] = 0.0;
   out_1603517642333887179[211] = 0.0;
   out_1603517642333887179[212] = 0.0;
   out_1603517642333887179[213] = 0.0;
   out_1603517642333887179[214] = 0.0;
   out_1603517642333887179[215] = 0.0;
   out_1603517642333887179[216] = 0.0;
   out_1603517642333887179[217] = 0.0;
   out_1603517642333887179[218] = 0.0;
   out_1603517642333887179[219] = 0.0;
   out_1603517642333887179[220] = 0.0;
   out_1603517642333887179[221] = 0.0;
   out_1603517642333887179[222] = 0.0;
   out_1603517642333887179[223] = 0.0;
   out_1603517642333887179[224] = 0.0;
   out_1603517642333887179[225] = 0.0;
   out_1603517642333887179[226] = 0.0;
   out_1603517642333887179[227] = 0.0;
   out_1603517642333887179[228] = 1.0;
   out_1603517642333887179[229] = 0.0;
   out_1603517642333887179[230] = 0.0;
   out_1603517642333887179[231] = 0.0;
   out_1603517642333887179[232] = 0.0;
   out_1603517642333887179[233] = 0.0;
   out_1603517642333887179[234] = 0.0;
   out_1603517642333887179[235] = 0.0;
   out_1603517642333887179[236] = 0.0;
   out_1603517642333887179[237] = 0.0;
   out_1603517642333887179[238] = 0.0;
   out_1603517642333887179[239] = 0.0;
   out_1603517642333887179[240] = 0.0;
   out_1603517642333887179[241] = 0.0;
   out_1603517642333887179[242] = 0.0;
   out_1603517642333887179[243] = 0.0;
   out_1603517642333887179[244] = 0.0;
   out_1603517642333887179[245] = 0.0;
   out_1603517642333887179[246] = 0.0;
   out_1603517642333887179[247] = 1.0;
   out_1603517642333887179[248] = 0.0;
   out_1603517642333887179[249] = 0.0;
   out_1603517642333887179[250] = 0.0;
   out_1603517642333887179[251] = 0.0;
   out_1603517642333887179[252] = 0.0;
   out_1603517642333887179[253] = 0.0;
   out_1603517642333887179[254] = 0.0;
   out_1603517642333887179[255] = 0.0;
   out_1603517642333887179[256] = 0.0;
   out_1603517642333887179[257] = 0.0;
   out_1603517642333887179[258] = 0.0;
   out_1603517642333887179[259] = 0.0;
   out_1603517642333887179[260] = 0.0;
   out_1603517642333887179[261] = 0.0;
   out_1603517642333887179[262] = 0.0;
   out_1603517642333887179[263] = 0.0;
   out_1603517642333887179[264] = 0.0;
   out_1603517642333887179[265] = 0.0;
   out_1603517642333887179[266] = 1.0;
   out_1603517642333887179[267] = 0.0;
   out_1603517642333887179[268] = 0.0;
   out_1603517642333887179[269] = 0.0;
   out_1603517642333887179[270] = 0.0;
   out_1603517642333887179[271] = 0.0;
   out_1603517642333887179[272] = 0.0;
   out_1603517642333887179[273] = 0.0;
   out_1603517642333887179[274] = 0.0;
   out_1603517642333887179[275] = 0.0;
   out_1603517642333887179[276] = 0.0;
   out_1603517642333887179[277] = 0.0;
   out_1603517642333887179[278] = 0.0;
   out_1603517642333887179[279] = 0.0;
   out_1603517642333887179[280] = 0.0;
   out_1603517642333887179[281] = 0.0;
   out_1603517642333887179[282] = 0.0;
   out_1603517642333887179[283] = 0.0;
   out_1603517642333887179[284] = 0.0;
   out_1603517642333887179[285] = 1.0;
   out_1603517642333887179[286] = 0.0;
   out_1603517642333887179[287] = 0.0;
   out_1603517642333887179[288] = 0.0;
   out_1603517642333887179[289] = 0.0;
   out_1603517642333887179[290] = 0.0;
   out_1603517642333887179[291] = 0.0;
   out_1603517642333887179[292] = 0.0;
   out_1603517642333887179[293] = 0.0;
   out_1603517642333887179[294] = 0.0;
   out_1603517642333887179[295] = 0.0;
   out_1603517642333887179[296] = 0.0;
   out_1603517642333887179[297] = 0.0;
   out_1603517642333887179[298] = 0.0;
   out_1603517642333887179[299] = 0.0;
   out_1603517642333887179[300] = 0.0;
   out_1603517642333887179[301] = 0.0;
   out_1603517642333887179[302] = 0.0;
   out_1603517642333887179[303] = 0.0;
   out_1603517642333887179[304] = 1.0;
   out_1603517642333887179[305] = 0.0;
   out_1603517642333887179[306] = 0.0;
   out_1603517642333887179[307] = 0.0;
   out_1603517642333887179[308] = 0.0;
   out_1603517642333887179[309] = 0.0;
   out_1603517642333887179[310] = 0.0;
   out_1603517642333887179[311] = 0.0;
   out_1603517642333887179[312] = 0.0;
   out_1603517642333887179[313] = 0.0;
   out_1603517642333887179[314] = 0.0;
   out_1603517642333887179[315] = 0.0;
   out_1603517642333887179[316] = 0.0;
   out_1603517642333887179[317] = 0.0;
   out_1603517642333887179[318] = 0.0;
   out_1603517642333887179[319] = 0.0;
   out_1603517642333887179[320] = 0.0;
   out_1603517642333887179[321] = 0.0;
   out_1603517642333887179[322] = 0.0;
   out_1603517642333887179[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_7667503558649501108) {
   out_7667503558649501108[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_7667503558649501108[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_7667503558649501108[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_7667503558649501108[3] = dt*state[12] + state[3];
   out_7667503558649501108[4] = dt*state[13] + state[4];
   out_7667503558649501108[5] = dt*state[14] + state[5];
   out_7667503558649501108[6] = state[6];
   out_7667503558649501108[7] = state[7];
   out_7667503558649501108[8] = state[8];
   out_7667503558649501108[9] = state[9];
   out_7667503558649501108[10] = state[10];
   out_7667503558649501108[11] = state[11];
   out_7667503558649501108[12] = state[12];
   out_7667503558649501108[13] = state[13];
   out_7667503558649501108[14] = state[14];
   out_7667503558649501108[15] = state[15];
   out_7667503558649501108[16] = state[16];
   out_7667503558649501108[17] = state[17];
}
void F_fun(double *state, double dt, double *out_511084721946604463) {
   out_511084721946604463[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_511084721946604463[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_511084721946604463[2] = 0;
   out_511084721946604463[3] = 0;
   out_511084721946604463[4] = 0;
   out_511084721946604463[5] = 0;
   out_511084721946604463[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_511084721946604463[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_511084721946604463[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_511084721946604463[9] = 0;
   out_511084721946604463[10] = 0;
   out_511084721946604463[11] = 0;
   out_511084721946604463[12] = 0;
   out_511084721946604463[13] = 0;
   out_511084721946604463[14] = 0;
   out_511084721946604463[15] = 0;
   out_511084721946604463[16] = 0;
   out_511084721946604463[17] = 0;
   out_511084721946604463[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_511084721946604463[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_511084721946604463[20] = 0;
   out_511084721946604463[21] = 0;
   out_511084721946604463[22] = 0;
   out_511084721946604463[23] = 0;
   out_511084721946604463[24] = 0;
   out_511084721946604463[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_511084721946604463[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_511084721946604463[27] = 0;
   out_511084721946604463[28] = 0;
   out_511084721946604463[29] = 0;
   out_511084721946604463[30] = 0;
   out_511084721946604463[31] = 0;
   out_511084721946604463[32] = 0;
   out_511084721946604463[33] = 0;
   out_511084721946604463[34] = 0;
   out_511084721946604463[35] = 0;
   out_511084721946604463[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_511084721946604463[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_511084721946604463[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_511084721946604463[39] = 0;
   out_511084721946604463[40] = 0;
   out_511084721946604463[41] = 0;
   out_511084721946604463[42] = 0;
   out_511084721946604463[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_511084721946604463[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_511084721946604463[45] = 0;
   out_511084721946604463[46] = 0;
   out_511084721946604463[47] = 0;
   out_511084721946604463[48] = 0;
   out_511084721946604463[49] = 0;
   out_511084721946604463[50] = 0;
   out_511084721946604463[51] = 0;
   out_511084721946604463[52] = 0;
   out_511084721946604463[53] = 0;
   out_511084721946604463[54] = 0;
   out_511084721946604463[55] = 0;
   out_511084721946604463[56] = 0;
   out_511084721946604463[57] = 1;
   out_511084721946604463[58] = 0;
   out_511084721946604463[59] = 0;
   out_511084721946604463[60] = 0;
   out_511084721946604463[61] = 0;
   out_511084721946604463[62] = 0;
   out_511084721946604463[63] = 0;
   out_511084721946604463[64] = 0;
   out_511084721946604463[65] = 0;
   out_511084721946604463[66] = dt;
   out_511084721946604463[67] = 0;
   out_511084721946604463[68] = 0;
   out_511084721946604463[69] = 0;
   out_511084721946604463[70] = 0;
   out_511084721946604463[71] = 0;
   out_511084721946604463[72] = 0;
   out_511084721946604463[73] = 0;
   out_511084721946604463[74] = 0;
   out_511084721946604463[75] = 0;
   out_511084721946604463[76] = 1;
   out_511084721946604463[77] = 0;
   out_511084721946604463[78] = 0;
   out_511084721946604463[79] = 0;
   out_511084721946604463[80] = 0;
   out_511084721946604463[81] = 0;
   out_511084721946604463[82] = 0;
   out_511084721946604463[83] = 0;
   out_511084721946604463[84] = 0;
   out_511084721946604463[85] = dt;
   out_511084721946604463[86] = 0;
   out_511084721946604463[87] = 0;
   out_511084721946604463[88] = 0;
   out_511084721946604463[89] = 0;
   out_511084721946604463[90] = 0;
   out_511084721946604463[91] = 0;
   out_511084721946604463[92] = 0;
   out_511084721946604463[93] = 0;
   out_511084721946604463[94] = 0;
   out_511084721946604463[95] = 1;
   out_511084721946604463[96] = 0;
   out_511084721946604463[97] = 0;
   out_511084721946604463[98] = 0;
   out_511084721946604463[99] = 0;
   out_511084721946604463[100] = 0;
   out_511084721946604463[101] = 0;
   out_511084721946604463[102] = 0;
   out_511084721946604463[103] = 0;
   out_511084721946604463[104] = dt;
   out_511084721946604463[105] = 0;
   out_511084721946604463[106] = 0;
   out_511084721946604463[107] = 0;
   out_511084721946604463[108] = 0;
   out_511084721946604463[109] = 0;
   out_511084721946604463[110] = 0;
   out_511084721946604463[111] = 0;
   out_511084721946604463[112] = 0;
   out_511084721946604463[113] = 0;
   out_511084721946604463[114] = 1;
   out_511084721946604463[115] = 0;
   out_511084721946604463[116] = 0;
   out_511084721946604463[117] = 0;
   out_511084721946604463[118] = 0;
   out_511084721946604463[119] = 0;
   out_511084721946604463[120] = 0;
   out_511084721946604463[121] = 0;
   out_511084721946604463[122] = 0;
   out_511084721946604463[123] = 0;
   out_511084721946604463[124] = 0;
   out_511084721946604463[125] = 0;
   out_511084721946604463[126] = 0;
   out_511084721946604463[127] = 0;
   out_511084721946604463[128] = 0;
   out_511084721946604463[129] = 0;
   out_511084721946604463[130] = 0;
   out_511084721946604463[131] = 0;
   out_511084721946604463[132] = 0;
   out_511084721946604463[133] = 1;
   out_511084721946604463[134] = 0;
   out_511084721946604463[135] = 0;
   out_511084721946604463[136] = 0;
   out_511084721946604463[137] = 0;
   out_511084721946604463[138] = 0;
   out_511084721946604463[139] = 0;
   out_511084721946604463[140] = 0;
   out_511084721946604463[141] = 0;
   out_511084721946604463[142] = 0;
   out_511084721946604463[143] = 0;
   out_511084721946604463[144] = 0;
   out_511084721946604463[145] = 0;
   out_511084721946604463[146] = 0;
   out_511084721946604463[147] = 0;
   out_511084721946604463[148] = 0;
   out_511084721946604463[149] = 0;
   out_511084721946604463[150] = 0;
   out_511084721946604463[151] = 0;
   out_511084721946604463[152] = 1;
   out_511084721946604463[153] = 0;
   out_511084721946604463[154] = 0;
   out_511084721946604463[155] = 0;
   out_511084721946604463[156] = 0;
   out_511084721946604463[157] = 0;
   out_511084721946604463[158] = 0;
   out_511084721946604463[159] = 0;
   out_511084721946604463[160] = 0;
   out_511084721946604463[161] = 0;
   out_511084721946604463[162] = 0;
   out_511084721946604463[163] = 0;
   out_511084721946604463[164] = 0;
   out_511084721946604463[165] = 0;
   out_511084721946604463[166] = 0;
   out_511084721946604463[167] = 0;
   out_511084721946604463[168] = 0;
   out_511084721946604463[169] = 0;
   out_511084721946604463[170] = 0;
   out_511084721946604463[171] = 1;
   out_511084721946604463[172] = 0;
   out_511084721946604463[173] = 0;
   out_511084721946604463[174] = 0;
   out_511084721946604463[175] = 0;
   out_511084721946604463[176] = 0;
   out_511084721946604463[177] = 0;
   out_511084721946604463[178] = 0;
   out_511084721946604463[179] = 0;
   out_511084721946604463[180] = 0;
   out_511084721946604463[181] = 0;
   out_511084721946604463[182] = 0;
   out_511084721946604463[183] = 0;
   out_511084721946604463[184] = 0;
   out_511084721946604463[185] = 0;
   out_511084721946604463[186] = 0;
   out_511084721946604463[187] = 0;
   out_511084721946604463[188] = 0;
   out_511084721946604463[189] = 0;
   out_511084721946604463[190] = 1;
   out_511084721946604463[191] = 0;
   out_511084721946604463[192] = 0;
   out_511084721946604463[193] = 0;
   out_511084721946604463[194] = 0;
   out_511084721946604463[195] = 0;
   out_511084721946604463[196] = 0;
   out_511084721946604463[197] = 0;
   out_511084721946604463[198] = 0;
   out_511084721946604463[199] = 0;
   out_511084721946604463[200] = 0;
   out_511084721946604463[201] = 0;
   out_511084721946604463[202] = 0;
   out_511084721946604463[203] = 0;
   out_511084721946604463[204] = 0;
   out_511084721946604463[205] = 0;
   out_511084721946604463[206] = 0;
   out_511084721946604463[207] = 0;
   out_511084721946604463[208] = 0;
   out_511084721946604463[209] = 1;
   out_511084721946604463[210] = 0;
   out_511084721946604463[211] = 0;
   out_511084721946604463[212] = 0;
   out_511084721946604463[213] = 0;
   out_511084721946604463[214] = 0;
   out_511084721946604463[215] = 0;
   out_511084721946604463[216] = 0;
   out_511084721946604463[217] = 0;
   out_511084721946604463[218] = 0;
   out_511084721946604463[219] = 0;
   out_511084721946604463[220] = 0;
   out_511084721946604463[221] = 0;
   out_511084721946604463[222] = 0;
   out_511084721946604463[223] = 0;
   out_511084721946604463[224] = 0;
   out_511084721946604463[225] = 0;
   out_511084721946604463[226] = 0;
   out_511084721946604463[227] = 0;
   out_511084721946604463[228] = 1;
   out_511084721946604463[229] = 0;
   out_511084721946604463[230] = 0;
   out_511084721946604463[231] = 0;
   out_511084721946604463[232] = 0;
   out_511084721946604463[233] = 0;
   out_511084721946604463[234] = 0;
   out_511084721946604463[235] = 0;
   out_511084721946604463[236] = 0;
   out_511084721946604463[237] = 0;
   out_511084721946604463[238] = 0;
   out_511084721946604463[239] = 0;
   out_511084721946604463[240] = 0;
   out_511084721946604463[241] = 0;
   out_511084721946604463[242] = 0;
   out_511084721946604463[243] = 0;
   out_511084721946604463[244] = 0;
   out_511084721946604463[245] = 0;
   out_511084721946604463[246] = 0;
   out_511084721946604463[247] = 1;
   out_511084721946604463[248] = 0;
   out_511084721946604463[249] = 0;
   out_511084721946604463[250] = 0;
   out_511084721946604463[251] = 0;
   out_511084721946604463[252] = 0;
   out_511084721946604463[253] = 0;
   out_511084721946604463[254] = 0;
   out_511084721946604463[255] = 0;
   out_511084721946604463[256] = 0;
   out_511084721946604463[257] = 0;
   out_511084721946604463[258] = 0;
   out_511084721946604463[259] = 0;
   out_511084721946604463[260] = 0;
   out_511084721946604463[261] = 0;
   out_511084721946604463[262] = 0;
   out_511084721946604463[263] = 0;
   out_511084721946604463[264] = 0;
   out_511084721946604463[265] = 0;
   out_511084721946604463[266] = 1;
   out_511084721946604463[267] = 0;
   out_511084721946604463[268] = 0;
   out_511084721946604463[269] = 0;
   out_511084721946604463[270] = 0;
   out_511084721946604463[271] = 0;
   out_511084721946604463[272] = 0;
   out_511084721946604463[273] = 0;
   out_511084721946604463[274] = 0;
   out_511084721946604463[275] = 0;
   out_511084721946604463[276] = 0;
   out_511084721946604463[277] = 0;
   out_511084721946604463[278] = 0;
   out_511084721946604463[279] = 0;
   out_511084721946604463[280] = 0;
   out_511084721946604463[281] = 0;
   out_511084721946604463[282] = 0;
   out_511084721946604463[283] = 0;
   out_511084721946604463[284] = 0;
   out_511084721946604463[285] = 1;
   out_511084721946604463[286] = 0;
   out_511084721946604463[287] = 0;
   out_511084721946604463[288] = 0;
   out_511084721946604463[289] = 0;
   out_511084721946604463[290] = 0;
   out_511084721946604463[291] = 0;
   out_511084721946604463[292] = 0;
   out_511084721946604463[293] = 0;
   out_511084721946604463[294] = 0;
   out_511084721946604463[295] = 0;
   out_511084721946604463[296] = 0;
   out_511084721946604463[297] = 0;
   out_511084721946604463[298] = 0;
   out_511084721946604463[299] = 0;
   out_511084721946604463[300] = 0;
   out_511084721946604463[301] = 0;
   out_511084721946604463[302] = 0;
   out_511084721946604463[303] = 0;
   out_511084721946604463[304] = 1;
   out_511084721946604463[305] = 0;
   out_511084721946604463[306] = 0;
   out_511084721946604463[307] = 0;
   out_511084721946604463[308] = 0;
   out_511084721946604463[309] = 0;
   out_511084721946604463[310] = 0;
   out_511084721946604463[311] = 0;
   out_511084721946604463[312] = 0;
   out_511084721946604463[313] = 0;
   out_511084721946604463[314] = 0;
   out_511084721946604463[315] = 0;
   out_511084721946604463[316] = 0;
   out_511084721946604463[317] = 0;
   out_511084721946604463[318] = 0;
   out_511084721946604463[319] = 0;
   out_511084721946604463[320] = 0;
   out_511084721946604463[321] = 0;
   out_511084721946604463[322] = 0;
   out_511084721946604463[323] = 1;
}
void h_4(double *state, double *unused, double *out_6875083453342140332) {
   out_6875083453342140332[0] = state[6] + state[9];
   out_6875083453342140332[1] = state[7] + state[10];
   out_6875083453342140332[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_6756036027372967914) {
   out_6756036027372967914[0] = 0;
   out_6756036027372967914[1] = 0;
   out_6756036027372967914[2] = 0;
   out_6756036027372967914[3] = 0;
   out_6756036027372967914[4] = 0;
   out_6756036027372967914[5] = 0;
   out_6756036027372967914[6] = 1;
   out_6756036027372967914[7] = 0;
   out_6756036027372967914[8] = 0;
   out_6756036027372967914[9] = 1;
   out_6756036027372967914[10] = 0;
   out_6756036027372967914[11] = 0;
   out_6756036027372967914[12] = 0;
   out_6756036027372967914[13] = 0;
   out_6756036027372967914[14] = 0;
   out_6756036027372967914[15] = 0;
   out_6756036027372967914[16] = 0;
   out_6756036027372967914[17] = 0;
   out_6756036027372967914[18] = 0;
   out_6756036027372967914[19] = 0;
   out_6756036027372967914[20] = 0;
   out_6756036027372967914[21] = 0;
   out_6756036027372967914[22] = 0;
   out_6756036027372967914[23] = 0;
   out_6756036027372967914[24] = 0;
   out_6756036027372967914[25] = 1;
   out_6756036027372967914[26] = 0;
   out_6756036027372967914[27] = 0;
   out_6756036027372967914[28] = 1;
   out_6756036027372967914[29] = 0;
   out_6756036027372967914[30] = 0;
   out_6756036027372967914[31] = 0;
   out_6756036027372967914[32] = 0;
   out_6756036027372967914[33] = 0;
   out_6756036027372967914[34] = 0;
   out_6756036027372967914[35] = 0;
   out_6756036027372967914[36] = 0;
   out_6756036027372967914[37] = 0;
   out_6756036027372967914[38] = 0;
   out_6756036027372967914[39] = 0;
   out_6756036027372967914[40] = 0;
   out_6756036027372967914[41] = 0;
   out_6756036027372967914[42] = 0;
   out_6756036027372967914[43] = 0;
   out_6756036027372967914[44] = 1;
   out_6756036027372967914[45] = 0;
   out_6756036027372967914[46] = 0;
   out_6756036027372967914[47] = 1;
   out_6756036027372967914[48] = 0;
   out_6756036027372967914[49] = 0;
   out_6756036027372967914[50] = 0;
   out_6756036027372967914[51] = 0;
   out_6756036027372967914[52] = 0;
   out_6756036027372967914[53] = 0;
}
void h_10(double *state, double *unused, double *out_7929723339359383661) {
   out_7929723339359383661[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_7929723339359383661[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_7929723339359383661[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_9149339136637678392) {
   out_9149339136637678392[0] = 0;
   out_9149339136637678392[1] = 9.8100000000000005*cos(state[1]);
   out_9149339136637678392[2] = 0;
   out_9149339136637678392[3] = 0;
   out_9149339136637678392[4] = -state[8];
   out_9149339136637678392[5] = state[7];
   out_9149339136637678392[6] = 0;
   out_9149339136637678392[7] = state[5];
   out_9149339136637678392[8] = -state[4];
   out_9149339136637678392[9] = 0;
   out_9149339136637678392[10] = 0;
   out_9149339136637678392[11] = 0;
   out_9149339136637678392[12] = 1;
   out_9149339136637678392[13] = 0;
   out_9149339136637678392[14] = 0;
   out_9149339136637678392[15] = 1;
   out_9149339136637678392[16] = 0;
   out_9149339136637678392[17] = 0;
   out_9149339136637678392[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_9149339136637678392[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_9149339136637678392[20] = 0;
   out_9149339136637678392[21] = state[8];
   out_9149339136637678392[22] = 0;
   out_9149339136637678392[23] = -state[6];
   out_9149339136637678392[24] = -state[5];
   out_9149339136637678392[25] = 0;
   out_9149339136637678392[26] = state[3];
   out_9149339136637678392[27] = 0;
   out_9149339136637678392[28] = 0;
   out_9149339136637678392[29] = 0;
   out_9149339136637678392[30] = 0;
   out_9149339136637678392[31] = 1;
   out_9149339136637678392[32] = 0;
   out_9149339136637678392[33] = 0;
   out_9149339136637678392[34] = 1;
   out_9149339136637678392[35] = 0;
   out_9149339136637678392[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_9149339136637678392[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_9149339136637678392[38] = 0;
   out_9149339136637678392[39] = -state[7];
   out_9149339136637678392[40] = state[6];
   out_9149339136637678392[41] = 0;
   out_9149339136637678392[42] = state[4];
   out_9149339136637678392[43] = -state[3];
   out_9149339136637678392[44] = 0;
   out_9149339136637678392[45] = 0;
   out_9149339136637678392[46] = 0;
   out_9149339136637678392[47] = 0;
   out_9149339136637678392[48] = 0;
   out_9149339136637678392[49] = 0;
   out_9149339136637678392[50] = 1;
   out_9149339136637678392[51] = 0;
   out_9149339136637678392[52] = 0;
   out_9149339136637678392[53] = 1;
}
void h_13(double *state, double *unused, double *out_3455882260175699626) {
   out_3455882260175699626[0] = state[3];
   out_3455882260175699626[1] = state[4];
   out_3455882260175699626[2] = state[5];
}
void H_13(double *state, double *unused, double *out_8478434221004250901) {
   out_8478434221004250901[0] = 0;
   out_8478434221004250901[1] = 0;
   out_8478434221004250901[2] = 0;
   out_8478434221004250901[3] = 1;
   out_8478434221004250901[4] = 0;
   out_8478434221004250901[5] = 0;
   out_8478434221004250901[6] = 0;
   out_8478434221004250901[7] = 0;
   out_8478434221004250901[8] = 0;
   out_8478434221004250901[9] = 0;
   out_8478434221004250901[10] = 0;
   out_8478434221004250901[11] = 0;
   out_8478434221004250901[12] = 0;
   out_8478434221004250901[13] = 0;
   out_8478434221004250901[14] = 0;
   out_8478434221004250901[15] = 0;
   out_8478434221004250901[16] = 0;
   out_8478434221004250901[17] = 0;
   out_8478434221004250901[18] = 0;
   out_8478434221004250901[19] = 0;
   out_8478434221004250901[20] = 0;
   out_8478434221004250901[21] = 0;
   out_8478434221004250901[22] = 1;
   out_8478434221004250901[23] = 0;
   out_8478434221004250901[24] = 0;
   out_8478434221004250901[25] = 0;
   out_8478434221004250901[26] = 0;
   out_8478434221004250901[27] = 0;
   out_8478434221004250901[28] = 0;
   out_8478434221004250901[29] = 0;
   out_8478434221004250901[30] = 0;
   out_8478434221004250901[31] = 0;
   out_8478434221004250901[32] = 0;
   out_8478434221004250901[33] = 0;
   out_8478434221004250901[34] = 0;
   out_8478434221004250901[35] = 0;
   out_8478434221004250901[36] = 0;
   out_8478434221004250901[37] = 0;
   out_8478434221004250901[38] = 0;
   out_8478434221004250901[39] = 0;
   out_8478434221004250901[40] = 0;
   out_8478434221004250901[41] = 1;
   out_8478434221004250901[42] = 0;
   out_8478434221004250901[43] = 0;
   out_8478434221004250901[44] = 0;
   out_8478434221004250901[45] = 0;
   out_8478434221004250901[46] = 0;
   out_8478434221004250901[47] = 0;
   out_8478434221004250901[48] = 0;
   out_8478434221004250901[49] = 0;
   out_8478434221004250901[50] = 0;
   out_8478434221004250901[51] = 0;
   out_8478434221004250901[52] = 0;
   out_8478434221004250901[53] = 0;
}
void h_14(double *state, double *unused, double *out_1546033242028536389) {
   out_1546033242028536389[0] = state[6];
   out_1546033242028536389[1] = state[7];
   out_1546033242028536389[2] = state[8];
}
void H_14(double *state, double *unused, double *out_3673247595077595618) {
   out_3673247595077595618[0] = 0;
   out_3673247595077595618[1] = 0;
   out_3673247595077595618[2] = 0;
   out_3673247595077595618[3] = 0;
   out_3673247595077595618[4] = 0;
   out_3673247595077595618[5] = 0;
   out_3673247595077595618[6] = 1;
   out_3673247595077595618[7] = 0;
   out_3673247595077595618[8] = 0;
   out_3673247595077595618[9] = 0;
   out_3673247595077595618[10] = 0;
   out_3673247595077595618[11] = 0;
   out_3673247595077595618[12] = 0;
   out_3673247595077595618[13] = 0;
   out_3673247595077595618[14] = 0;
   out_3673247595077595618[15] = 0;
   out_3673247595077595618[16] = 0;
   out_3673247595077595618[17] = 0;
   out_3673247595077595618[18] = 0;
   out_3673247595077595618[19] = 0;
   out_3673247595077595618[20] = 0;
   out_3673247595077595618[21] = 0;
   out_3673247595077595618[22] = 0;
   out_3673247595077595618[23] = 0;
   out_3673247595077595618[24] = 0;
   out_3673247595077595618[25] = 1;
   out_3673247595077595618[26] = 0;
   out_3673247595077595618[27] = 0;
   out_3673247595077595618[28] = 0;
   out_3673247595077595618[29] = 0;
   out_3673247595077595618[30] = 0;
   out_3673247595077595618[31] = 0;
   out_3673247595077595618[32] = 0;
   out_3673247595077595618[33] = 0;
   out_3673247595077595618[34] = 0;
   out_3673247595077595618[35] = 0;
   out_3673247595077595618[36] = 0;
   out_3673247595077595618[37] = 0;
   out_3673247595077595618[38] = 0;
   out_3673247595077595618[39] = 0;
   out_3673247595077595618[40] = 0;
   out_3673247595077595618[41] = 0;
   out_3673247595077595618[42] = 0;
   out_3673247595077595618[43] = 0;
   out_3673247595077595618[44] = 1;
   out_3673247595077595618[45] = 0;
   out_3673247595077595618[46] = 0;
   out_3673247595077595618[47] = 0;
   out_3673247595077595618[48] = 0;
   out_3673247595077595618[49] = 0;
   out_3673247595077595618[50] = 0;
   out_3673247595077595618[51] = 0;
   out_3673247595077595618[52] = 0;
   out_3673247595077595618[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_8355019928418992448) {
  err_fun(nom_x, delta_x, out_8355019928418992448);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7146860090573368202) {
  inv_err_fun(nom_x, true_x, out_7146860090573368202);
}
void pose_H_mod_fun(double *state, double *out_1603517642333887179) {
  H_mod_fun(state, out_1603517642333887179);
}
void pose_f_fun(double *state, double dt, double *out_7667503558649501108) {
  f_fun(state,  dt, out_7667503558649501108);
}
void pose_F_fun(double *state, double dt, double *out_511084721946604463) {
  F_fun(state,  dt, out_511084721946604463);
}
void pose_h_4(double *state, double *unused, double *out_6875083453342140332) {
  h_4(state, unused, out_6875083453342140332);
}
void pose_H_4(double *state, double *unused, double *out_6756036027372967914) {
  H_4(state, unused, out_6756036027372967914);
}
void pose_h_10(double *state, double *unused, double *out_7929723339359383661) {
  h_10(state, unused, out_7929723339359383661);
}
void pose_H_10(double *state, double *unused, double *out_9149339136637678392) {
  H_10(state, unused, out_9149339136637678392);
}
void pose_h_13(double *state, double *unused, double *out_3455882260175699626) {
  h_13(state, unused, out_3455882260175699626);
}
void pose_H_13(double *state, double *unused, double *out_8478434221004250901) {
  H_13(state, unused, out_8478434221004250901);
}
void pose_h_14(double *state, double *unused, double *out_1546033242028536389) {
  h_14(state, unused, out_1546033242028536389);
}
void pose_H_14(double *state, double *unused, double *out_3673247595077595618) {
  H_14(state, unused, out_3673247595077595618);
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
