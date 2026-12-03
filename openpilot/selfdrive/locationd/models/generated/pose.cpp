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
void err_fun(double *nom_x, double *delta_x, double *out_2472986140640899891) {
   out_2472986140640899891[0] = delta_x[0] + nom_x[0];
   out_2472986140640899891[1] = delta_x[1] + nom_x[1];
   out_2472986140640899891[2] = delta_x[2] + nom_x[2];
   out_2472986140640899891[3] = delta_x[3] + nom_x[3];
   out_2472986140640899891[4] = delta_x[4] + nom_x[4];
   out_2472986140640899891[5] = delta_x[5] + nom_x[5];
   out_2472986140640899891[6] = delta_x[6] + nom_x[6];
   out_2472986140640899891[7] = delta_x[7] + nom_x[7];
   out_2472986140640899891[8] = delta_x[8] + nom_x[8];
   out_2472986140640899891[9] = delta_x[9] + nom_x[9];
   out_2472986140640899891[10] = delta_x[10] + nom_x[10];
   out_2472986140640899891[11] = delta_x[11] + nom_x[11];
   out_2472986140640899891[12] = delta_x[12] + nom_x[12];
   out_2472986140640899891[13] = delta_x[13] + nom_x[13];
   out_2472986140640899891[14] = delta_x[14] + nom_x[14];
   out_2472986140640899891[15] = delta_x[15] + nom_x[15];
   out_2472986140640899891[16] = delta_x[16] + nom_x[16];
   out_2472986140640899891[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_8841689384933568813) {
   out_8841689384933568813[0] = -nom_x[0] + true_x[0];
   out_8841689384933568813[1] = -nom_x[1] + true_x[1];
   out_8841689384933568813[2] = -nom_x[2] + true_x[2];
   out_8841689384933568813[3] = -nom_x[3] + true_x[3];
   out_8841689384933568813[4] = -nom_x[4] + true_x[4];
   out_8841689384933568813[5] = -nom_x[5] + true_x[5];
   out_8841689384933568813[6] = -nom_x[6] + true_x[6];
   out_8841689384933568813[7] = -nom_x[7] + true_x[7];
   out_8841689384933568813[8] = -nom_x[8] + true_x[8];
   out_8841689384933568813[9] = -nom_x[9] + true_x[9];
   out_8841689384933568813[10] = -nom_x[10] + true_x[10];
   out_8841689384933568813[11] = -nom_x[11] + true_x[11];
   out_8841689384933568813[12] = -nom_x[12] + true_x[12];
   out_8841689384933568813[13] = -nom_x[13] + true_x[13];
   out_8841689384933568813[14] = -nom_x[14] + true_x[14];
   out_8841689384933568813[15] = -nom_x[15] + true_x[15];
   out_8841689384933568813[16] = -nom_x[16] + true_x[16];
   out_8841689384933568813[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_3235265609282151786) {
   out_3235265609282151786[0] = 1.0;
   out_3235265609282151786[1] = 0.0;
   out_3235265609282151786[2] = 0.0;
   out_3235265609282151786[3] = 0.0;
   out_3235265609282151786[4] = 0.0;
   out_3235265609282151786[5] = 0.0;
   out_3235265609282151786[6] = 0.0;
   out_3235265609282151786[7] = 0.0;
   out_3235265609282151786[8] = 0.0;
   out_3235265609282151786[9] = 0.0;
   out_3235265609282151786[10] = 0.0;
   out_3235265609282151786[11] = 0.0;
   out_3235265609282151786[12] = 0.0;
   out_3235265609282151786[13] = 0.0;
   out_3235265609282151786[14] = 0.0;
   out_3235265609282151786[15] = 0.0;
   out_3235265609282151786[16] = 0.0;
   out_3235265609282151786[17] = 0.0;
   out_3235265609282151786[18] = 0.0;
   out_3235265609282151786[19] = 1.0;
   out_3235265609282151786[20] = 0.0;
   out_3235265609282151786[21] = 0.0;
   out_3235265609282151786[22] = 0.0;
   out_3235265609282151786[23] = 0.0;
   out_3235265609282151786[24] = 0.0;
   out_3235265609282151786[25] = 0.0;
   out_3235265609282151786[26] = 0.0;
   out_3235265609282151786[27] = 0.0;
   out_3235265609282151786[28] = 0.0;
   out_3235265609282151786[29] = 0.0;
   out_3235265609282151786[30] = 0.0;
   out_3235265609282151786[31] = 0.0;
   out_3235265609282151786[32] = 0.0;
   out_3235265609282151786[33] = 0.0;
   out_3235265609282151786[34] = 0.0;
   out_3235265609282151786[35] = 0.0;
   out_3235265609282151786[36] = 0.0;
   out_3235265609282151786[37] = 0.0;
   out_3235265609282151786[38] = 1.0;
   out_3235265609282151786[39] = 0.0;
   out_3235265609282151786[40] = 0.0;
   out_3235265609282151786[41] = 0.0;
   out_3235265609282151786[42] = 0.0;
   out_3235265609282151786[43] = 0.0;
   out_3235265609282151786[44] = 0.0;
   out_3235265609282151786[45] = 0.0;
   out_3235265609282151786[46] = 0.0;
   out_3235265609282151786[47] = 0.0;
   out_3235265609282151786[48] = 0.0;
   out_3235265609282151786[49] = 0.0;
   out_3235265609282151786[50] = 0.0;
   out_3235265609282151786[51] = 0.0;
   out_3235265609282151786[52] = 0.0;
   out_3235265609282151786[53] = 0.0;
   out_3235265609282151786[54] = 0.0;
   out_3235265609282151786[55] = 0.0;
   out_3235265609282151786[56] = 0.0;
   out_3235265609282151786[57] = 1.0;
   out_3235265609282151786[58] = 0.0;
   out_3235265609282151786[59] = 0.0;
   out_3235265609282151786[60] = 0.0;
   out_3235265609282151786[61] = 0.0;
   out_3235265609282151786[62] = 0.0;
   out_3235265609282151786[63] = 0.0;
   out_3235265609282151786[64] = 0.0;
   out_3235265609282151786[65] = 0.0;
   out_3235265609282151786[66] = 0.0;
   out_3235265609282151786[67] = 0.0;
   out_3235265609282151786[68] = 0.0;
   out_3235265609282151786[69] = 0.0;
   out_3235265609282151786[70] = 0.0;
   out_3235265609282151786[71] = 0.0;
   out_3235265609282151786[72] = 0.0;
   out_3235265609282151786[73] = 0.0;
   out_3235265609282151786[74] = 0.0;
   out_3235265609282151786[75] = 0.0;
   out_3235265609282151786[76] = 1.0;
   out_3235265609282151786[77] = 0.0;
   out_3235265609282151786[78] = 0.0;
   out_3235265609282151786[79] = 0.0;
   out_3235265609282151786[80] = 0.0;
   out_3235265609282151786[81] = 0.0;
   out_3235265609282151786[82] = 0.0;
   out_3235265609282151786[83] = 0.0;
   out_3235265609282151786[84] = 0.0;
   out_3235265609282151786[85] = 0.0;
   out_3235265609282151786[86] = 0.0;
   out_3235265609282151786[87] = 0.0;
   out_3235265609282151786[88] = 0.0;
   out_3235265609282151786[89] = 0.0;
   out_3235265609282151786[90] = 0.0;
   out_3235265609282151786[91] = 0.0;
   out_3235265609282151786[92] = 0.0;
   out_3235265609282151786[93] = 0.0;
   out_3235265609282151786[94] = 0.0;
   out_3235265609282151786[95] = 1.0;
   out_3235265609282151786[96] = 0.0;
   out_3235265609282151786[97] = 0.0;
   out_3235265609282151786[98] = 0.0;
   out_3235265609282151786[99] = 0.0;
   out_3235265609282151786[100] = 0.0;
   out_3235265609282151786[101] = 0.0;
   out_3235265609282151786[102] = 0.0;
   out_3235265609282151786[103] = 0.0;
   out_3235265609282151786[104] = 0.0;
   out_3235265609282151786[105] = 0.0;
   out_3235265609282151786[106] = 0.0;
   out_3235265609282151786[107] = 0.0;
   out_3235265609282151786[108] = 0.0;
   out_3235265609282151786[109] = 0.0;
   out_3235265609282151786[110] = 0.0;
   out_3235265609282151786[111] = 0.0;
   out_3235265609282151786[112] = 0.0;
   out_3235265609282151786[113] = 0.0;
   out_3235265609282151786[114] = 1.0;
   out_3235265609282151786[115] = 0.0;
   out_3235265609282151786[116] = 0.0;
   out_3235265609282151786[117] = 0.0;
   out_3235265609282151786[118] = 0.0;
   out_3235265609282151786[119] = 0.0;
   out_3235265609282151786[120] = 0.0;
   out_3235265609282151786[121] = 0.0;
   out_3235265609282151786[122] = 0.0;
   out_3235265609282151786[123] = 0.0;
   out_3235265609282151786[124] = 0.0;
   out_3235265609282151786[125] = 0.0;
   out_3235265609282151786[126] = 0.0;
   out_3235265609282151786[127] = 0.0;
   out_3235265609282151786[128] = 0.0;
   out_3235265609282151786[129] = 0.0;
   out_3235265609282151786[130] = 0.0;
   out_3235265609282151786[131] = 0.0;
   out_3235265609282151786[132] = 0.0;
   out_3235265609282151786[133] = 1.0;
   out_3235265609282151786[134] = 0.0;
   out_3235265609282151786[135] = 0.0;
   out_3235265609282151786[136] = 0.0;
   out_3235265609282151786[137] = 0.0;
   out_3235265609282151786[138] = 0.0;
   out_3235265609282151786[139] = 0.0;
   out_3235265609282151786[140] = 0.0;
   out_3235265609282151786[141] = 0.0;
   out_3235265609282151786[142] = 0.0;
   out_3235265609282151786[143] = 0.0;
   out_3235265609282151786[144] = 0.0;
   out_3235265609282151786[145] = 0.0;
   out_3235265609282151786[146] = 0.0;
   out_3235265609282151786[147] = 0.0;
   out_3235265609282151786[148] = 0.0;
   out_3235265609282151786[149] = 0.0;
   out_3235265609282151786[150] = 0.0;
   out_3235265609282151786[151] = 0.0;
   out_3235265609282151786[152] = 1.0;
   out_3235265609282151786[153] = 0.0;
   out_3235265609282151786[154] = 0.0;
   out_3235265609282151786[155] = 0.0;
   out_3235265609282151786[156] = 0.0;
   out_3235265609282151786[157] = 0.0;
   out_3235265609282151786[158] = 0.0;
   out_3235265609282151786[159] = 0.0;
   out_3235265609282151786[160] = 0.0;
   out_3235265609282151786[161] = 0.0;
   out_3235265609282151786[162] = 0.0;
   out_3235265609282151786[163] = 0.0;
   out_3235265609282151786[164] = 0.0;
   out_3235265609282151786[165] = 0.0;
   out_3235265609282151786[166] = 0.0;
   out_3235265609282151786[167] = 0.0;
   out_3235265609282151786[168] = 0.0;
   out_3235265609282151786[169] = 0.0;
   out_3235265609282151786[170] = 0.0;
   out_3235265609282151786[171] = 1.0;
   out_3235265609282151786[172] = 0.0;
   out_3235265609282151786[173] = 0.0;
   out_3235265609282151786[174] = 0.0;
   out_3235265609282151786[175] = 0.0;
   out_3235265609282151786[176] = 0.0;
   out_3235265609282151786[177] = 0.0;
   out_3235265609282151786[178] = 0.0;
   out_3235265609282151786[179] = 0.0;
   out_3235265609282151786[180] = 0.0;
   out_3235265609282151786[181] = 0.0;
   out_3235265609282151786[182] = 0.0;
   out_3235265609282151786[183] = 0.0;
   out_3235265609282151786[184] = 0.0;
   out_3235265609282151786[185] = 0.0;
   out_3235265609282151786[186] = 0.0;
   out_3235265609282151786[187] = 0.0;
   out_3235265609282151786[188] = 0.0;
   out_3235265609282151786[189] = 0.0;
   out_3235265609282151786[190] = 1.0;
   out_3235265609282151786[191] = 0.0;
   out_3235265609282151786[192] = 0.0;
   out_3235265609282151786[193] = 0.0;
   out_3235265609282151786[194] = 0.0;
   out_3235265609282151786[195] = 0.0;
   out_3235265609282151786[196] = 0.0;
   out_3235265609282151786[197] = 0.0;
   out_3235265609282151786[198] = 0.0;
   out_3235265609282151786[199] = 0.0;
   out_3235265609282151786[200] = 0.0;
   out_3235265609282151786[201] = 0.0;
   out_3235265609282151786[202] = 0.0;
   out_3235265609282151786[203] = 0.0;
   out_3235265609282151786[204] = 0.0;
   out_3235265609282151786[205] = 0.0;
   out_3235265609282151786[206] = 0.0;
   out_3235265609282151786[207] = 0.0;
   out_3235265609282151786[208] = 0.0;
   out_3235265609282151786[209] = 1.0;
   out_3235265609282151786[210] = 0.0;
   out_3235265609282151786[211] = 0.0;
   out_3235265609282151786[212] = 0.0;
   out_3235265609282151786[213] = 0.0;
   out_3235265609282151786[214] = 0.0;
   out_3235265609282151786[215] = 0.0;
   out_3235265609282151786[216] = 0.0;
   out_3235265609282151786[217] = 0.0;
   out_3235265609282151786[218] = 0.0;
   out_3235265609282151786[219] = 0.0;
   out_3235265609282151786[220] = 0.0;
   out_3235265609282151786[221] = 0.0;
   out_3235265609282151786[222] = 0.0;
   out_3235265609282151786[223] = 0.0;
   out_3235265609282151786[224] = 0.0;
   out_3235265609282151786[225] = 0.0;
   out_3235265609282151786[226] = 0.0;
   out_3235265609282151786[227] = 0.0;
   out_3235265609282151786[228] = 1.0;
   out_3235265609282151786[229] = 0.0;
   out_3235265609282151786[230] = 0.0;
   out_3235265609282151786[231] = 0.0;
   out_3235265609282151786[232] = 0.0;
   out_3235265609282151786[233] = 0.0;
   out_3235265609282151786[234] = 0.0;
   out_3235265609282151786[235] = 0.0;
   out_3235265609282151786[236] = 0.0;
   out_3235265609282151786[237] = 0.0;
   out_3235265609282151786[238] = 0.0;
   out_3235265609282151786[239] = 0.0;
   out_3235265609282151786[240] = 0.0;
   out_3235265609282151786[241] = 0.0;
   out_3235265609282151786[242] = 0.0;
   out_3235265609282151786[243] = 0.0;
   out_3235265609282151786[244] = 0.0;
   out_3235265609282151786[245] = 0.0;
   out_3235265609282151786[246] = 0.0;
   out_3235265609282151786[247] = 1.0;
   out_3235265609282151786[248] = 0.0;
   out_3235265609282151786[249] = 0.0;
   out_3235265609282151786[250] = 0.0;
   out_3235265609282151786[251] = 0.0;
   out_3235265609282151786[252] = 0.0;
   out_3235265609282151786[253] = 0.0;
   out_3235265609282151786[254] = 0.0;
   out_3235265609282151786[255] = 0.0;
   out_3235265609282151786[256] = 0.0;
   out_3235265609282151786[257] = 0.0;
   out_3235265609282151786[258] = 0.0;
   out_3235265609282151786[259] = 0.0;
   out_3235265609282151786[260] = 0.0;
   out_3235265609282151786[261] = 0.0;
   out_3235265609282151786[262] = 0.0;
   out_3235265609282151786[263] = 0.0;
   out_3235265609282151786[264] = 0.0;
   out_3235265609282151786[265] = 0.0;
   out_3235265609282151786[266] = 1.0;
   out_3235265609282151786[267] = 0.0;
   out_3235265609282151786[268] = 0.0;
   out_3235265609282151786[269] = 0.0;
   out_3235265609282151786[270] = 0.0;
   out_3235265609282151786[271] = 0.0;
   out_3235265609282151786[272] = 0.0;
   out_3235265609282151786[273] = 0.0;
   out_3235265609282151786[274] = 0.0;
   out_3235265609282151786[275] = 0.0;
   out_3235265609282151786[276] = 0.0;
   out_3235265609282151786[277] = 0.0;
   out_3235265609282151786[278] = 0.0;
   out_3235265609282151786[279] = 0.0;
   out_3235265609282151786[280] = 0.0;
   out_3235265609282151786[281] = 0.0;
   out_3235265609282151786[282] = 0.0;
   out_3235265609282151786[283] = 0.0;
   out_3235265609282151786[284] = 0.0;
   out_3235265609282151786[285] = 1.0;
   out_3235265609282151786[286] = 0.0;
   out_3235265609282151786[287] = 0.0;
   out_3235265609282151786[288] = 0.0;
   out_3235265609282151786[289] = 0.0;
   out_3235265609282151786[290] = 0.0;
   out_3235265609282151786[291] = 0.0;
   out_3235265609282151786[292] = 0.0;
   out_3235265609282151786[293] = 0.0;
   out_3235265609282151786[294] = 0.0;
   out_3235265609282151786[295] = 0.0;
   out_3235265609282151786[296] = 0.0;
   out_3235265609282151786[297] = 0.0;
   out_3235265609282151786[298] = 0.0;
   out_3235265609282151786[299] = 0.0;
   out_3235265609282151786[300] = 0.0;
   out_3235265609282151786[301] = 0.0;
   out_3235265609282151786[302] = 0.0;
   out_3235265609282151786[303] = 0.0;
   out_3235265609282151786[304] = 1.0;
   out_3235265609282151786[305] = 0.0;
   out_3235265609282151786[306] = 0.0;
   out_3235265609282151786[307] = 0.0;
   out_3235265609282151786[308] = 0.0;
   out_3235265609282151786[309] = 0.0;
   out_3235265609282151786[310] = 0.0;
   out_3235265609282151786[311] = 0.0;
   out_3235265609282151786[312] = 0.0;
   out_3235265609282151786[313] = 0.0;
   out_3235265609282151786[314] = 0.0;
   out_3235265609282151786[315] = 0.0;
   out_3235265609282151786[316] = 0.0;
   out_3235265609282151786[317] = 0.0;
   out_3235265609282151786[318] = 0.0;
   out_3235265609282151786[319] = 0.0;
   out_3235265609282151786[320] = 0.0;
   out_3235265609282151786[321] = 0.0;
   out_3235265609282151786[322] = 0.0;
   out_3235265609282151786[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_7431466508695749842) {
   out_7431466508695749842[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_7431466508695749842[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_7431466508695749842[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_7431466508695749842[3] = dt*state[12] + state[3];
   out_7431466508695749842[4] = dt*state[13] + state[4];
   out_7431466508695749842[5] = dt*state[14] + state[5];
   out_7431466508695749842[6] = state[6];
   out_7431466508695749842[7] = state[7];
   out_7431466508695749842[8] = state[8];
   out_7431466508695749842[9] = state[9];
   out_7431466508695749842[10] = state[10];
   out_7431466508695749842[11] = state[11];
   out_7431466508695749842[12] = state[12];
   out_7431466508695749842[13] = state[13];
   out_7431466508695749842[14] = state[14];
   out_7431466508695749842[15] = state[15];
   out_7431466508695749842[16] = state[16];
   out_7431466508695749842[17] = state[17];
}
void F_fun(double *state, double dt, double *out_1179813906367722077) {
   out_1179813906367722077[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1179813906367722077[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1179813906367722077[2] = 0;
   out_1179813906367722077[3] = 0;
   out_1179813906367722077[4] = 0;
   out_1179813906367722077[5] = 0;
   out_1179813906367722077[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1179813906367722077[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1179813906367722077[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1179813906367722077[9] = 0;
   out_1179813906367722077[10] = 0;
   out_1179813906367722077[11] = 0;
   out_1179813906367722077[12] = 0;
   out_1179813906367722077[13] = 0;
   out_1179813906367722077[14] = 0;
   out_1179813906367722077[15] = 0;
   out_1179813906367722077[16] = 0;
   out_1179813906367722077[17] = 0;
   out_1179813906367722077[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1179813906367722077[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1179813906367722077[20] = 0;
   out_1179813906367722077[21] = 0;
   out_1179813906367722077[22] = 0;
   out_1179813906367722077[23] = 0;
   out_1179813906367722077[24] = 0;
   out_1179813906367722077[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1179813906367722077[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1179813906367722077[27] = 0;
   out_1179813906367722077[28] = 0;
   out_1179813906367722077[29] = 0;
   out_1179813906367722077[30] = 0;
   out_1179813906367722077[31] = 0;
   out_1179813906367722077[32] = 0;
   out_1179813906367722077[33] = 0;
   out_1179813906367722077[34] = 0;
   out_1179813906367722077[35] = 0;
   out_1179813906367722077[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1179813906367722077[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1179813906367722077[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1179813906367722077[39] = 0;
   out_1179813906367722077[40] = 0;
   out_1179813906367722077[41] = 0;
   out_1179813906367722077[42] = 0;
   out_1179813906367722077[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1179813906367722077[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1179813906367722077[45] = 0;
   out_1179813906367722077[46] = 0;
   out_1179813906367722077[47] = 0;
   out_1179813906367722077[48] = 0;
   out_1179813906367722077[49] = 0;
   out_1179813906367722077[50] = 0;
   out_1179813906367722077[51] = 0;
   out_1179813906367722077[52] = 0;
   out_1179813906367722077[53] = 0;
   out_1179813906367722077[54] = 0;
   out_1179813906367722077[55] = 0;
   out_1179813906367722077[56] = 0;
   out_1179813906367722077[57] = 1;
   out_1179813906367722077[58] = 0;
   out_1179813906367722077[59] = 0;
   out_1179813906367722077[60] = 0;
   out_1179813906367722077[61] = 0;
   out_1179813906367722077[62] = 0;
   out_1179813906367722077[63] = 0;
   out_1179813906367722077[64] = 0;
   out_1179813906367722077[65] = 0;
   out_1179813906367722077[66] = dt;
   out_1179813906367722077[67] = 0;
   out_1179813906367722077[68] = 0;
   out_1179813906367722077[69] = 0;
   out_1179813906367722077[70] = 0;
   out_1179813906367722077[71] = 0;
   out_1179813906367722077[72] = 0;
   out_1179813906367722077[73] = 0;
   out_1179813906367722077[74] = 0;
   out_1179813906367722077[75] = 0;
   out_1179813906367722077[76] = 1;
   out_1179813906367722077[77] = 0;
   out_1179813906367722077[78] = 0;
   out_1179813906367722077[79] = 0;
   out_1179813906367722077[80] = 0;
   out_1179813906367722077[81] = 0;
   out_1179813906367722077[82] = 0;
   out_1179813906367722077[83] = 0;
   out_1179813906367722077[84] = 0;
   out_1179813906367722077[85] = dt;
   out_1179813906367722077[86] = 0;
   out_1179813906367722077[87] = 0;
   out_1179813906367722077[88] = 0;
   out_1179813906367722077[89] = 0;
   out_1179813906367722077[90] = 0;
   out_1179813906367722077[91] = 0;
   out_1179813906367722077[92] = 0;
   out_1179813906367722077[93] = 0;
   out_1179813906367722077[94] = 0;
   out_1179813906367722077[95] = 1;
   out_1179813906367722077[96] = 0;
   out_1179813906367722077[97] = 0;
   out_1179813906367722077[98] = 0;
   out_1179813906367722077[99] = 0;
   out_1179813906367722077[100] = 0;
   out_1179813906367722077[101] = 0;
   out_1179813906367722077[102] = 0;
   out_1179813906367722077[103] = 0;
   out_1179813906367722077[104] = dt;
   out_1179813906367722077[105] = 0;
   out_1179813906367722077[106] = 0;
   out_1179813906367722077[107] = 0;
   out_1179813906367722077[108] = 0;
   out_1179813906367722077[109] = 0;
   out_1179813906367722077[110] = 0;
   out_1179813906367722077[111] = 0;
   out_1179813906367722077[112] = 0;
   out_1179813906367722077[113] = 0;
   out_1179813906367722077[114] = 1;
   out_1179813906367722077[115] = 0;
   out_1179813906367722077[116] = 0;
   out_1179813906367722077[117] = 0;
   out_1179813906367722077[118] = 0;
   out_1179813906367722077[119] = 0;
   out_1179813906367722077[120] = 0;
   out_1179813906367722077[121] = 0;
   out_1179813906367722077[122] = 0;
   out_1179813906367722077[123] = 0;
   out_1179813906367722077[124] = 0;
   out_1179813906367722077[125] = 0;
   out_1179813906367722077[126] = 0;
   out_1179813906367722077[127] = 0;
   out_1179813906367722077[128] = 0;
   out_1179813906367722077[129] = 0;
   out_1179813906367722077[130] = 0;
   out_1179813906367722077[131] = 0;
   out_1179813906367722077[132] = 0;
   out_1179813906367722077[133] = 1;
   out_1179813906367722077[134] = 0;
   out_1179813906367722077[135] = 0;
   out_1179813906367722077[136] = 0;
   out_1179813906367722077[137] = 0;
   out_1179813906367722077[138] = 0;
   out_1179813906367722077[139] = 0;
   out_1179813906367722077[140] = 0;
   out_1179813906367722077[141] = 0;
   out_1179813906367722077[142] = 0;
   out_1179813906367722077[143] = 0;
   out_1179813906367722077[144] = 0;
   out_1179813906367722077[145] = 0;
   out_1179813906367722077[146] = 0;
   out_1179813906367722077[147] = 0;
   out_1179813906367722077[148] = 0;
   out_1179813906367722077[149] = 0;
   out_1179813906367722077[150] = 0;
   out_1179813906367722077[151] = 0;
   out_1179813906367722077[152] = 1;
   out_1179813906367722077[153] = 0;
   out_1179813906367722077[154] = 0;
   out_1179813906367722077[155] = 0;
   out_1179813906367722077[156] = 0;
   out_1179813906367722077[157] = 0;
   out_1179813906367722077[158] = 0;
   out_1179813906367722077[159] = 0;
   out_1179813906367722077[160] = 0;
   out_1179813906367722077[161] = 0;
   out_1179813906367722077[162] = 0;
   out_1179813906367722077[163] = 0;
   out_1179813906367722077[164] = 0;
   out_1179813906367722077[165] = 0;
   out_1179813906367722077[166] = 0;
   out_1179813906367722077[167] = 0;
   out_1179813906367722077[168] = 0;
   out_1179813906367722077[169] = 0;
   out_1179813906367722077[170] = 0;
   out_1179813906367722077[171] = 1;
   out_1179813906367722077[172] = 0;
   out_1179813906367722077[173] = 0;
   out_1179813906367722077[174] = 0;
   out_1179813906367722077[175] = 0;
   out_1179813906367722077[176] = 0;
   out_1179813906367722077[177] = 0;
   out_1179813906367722077[178] = 0;
   out_1179813906367722077[179] = 0;
   out_1179813906367722077[180] = 0;
   out_1179813906367722077[181] = 0;
   out_1179813906367722077[182] = 0;
   out_1179813906367722077[183] = 0;
   out_1179813906367722077[184] = 0;
   out_1179813906367722077[185] = 0;
   out_1179813906367722077[186] = 0;
   out_1179813906367722077[187] = 0;
   out_1179813906367722077[188] = 0;
   out_1179813906367722077[189] = 0;
   out_1179813906367722077[190] = 1;
   out_1179813906367722077[191] = 0;
   out_1179813906367722077[192] = 0;
   out_1179813906367722077[193] = 0;
   out_1179813906367722077[194] = 0;
   out_1179813906367722077[195] = 0;
   out_1179813906367722077[196] = 0;
   out_1179813906367722077[197] = 0;
   out_1179813906367722077[198] = 0;
   out_1179813906367722077[199] = 0;
   out_1179813906367722077[200] = 0;
   out_1179813906367722077[201] = 0;
   out_1179813906367722077[202] = 0;
   out_1179813906367722077[203] = 0;
   out_1179813906367722077[204] = 0;
   out_1179813906367722077[205] = 0;
   out_1179813906367722077[206] = 0;
   out_1179813906367722077[207] = 0;
   out_1179813906367722077[208] = 0;
   out_1179813906367722077[209] = 1;
   out_1179813906367722077[210] = 0;
   out_1179813906367722077[211] = 0;
   out_1179813906367722077[212] = 0;
   out_1179813906367722077[213] = 0;
   out_1179813906367722077[214] = 0;
   out_1179813906367722077[215] = 0;
   out_1179813906367722077[216] = 0;
   out_1179813906367722077[217] = 0;
   out_1179813906367722077[218] = 0;
   out_1179813906367722077[219] = 0;
   out_1179813906367722077[220] = 0;
   out_1179813906367722077[221] = 0;
   out_1179813906367722077[222] = 0;
   out_1179813906367722077[223] = 0;
   out_1179813906367722077[224] = 0;
   out_1179813906367722077[225] = 0;
   out_1179813906367722077[226] = 0;
   out_1179813906367722077[227] = 0;
   out_1179813906367722077[228] = 1;
   out_1179813906367722077[229] = 0;
   out_1179813906367722077[230] = 0;
   out_1179813906367722077[231] = 0;
   out_1179813906367722077[232] = 0;
   out_1179813906367722077[233] = 0;
   out_1179813906367722077[234] = 0;
   out_1179813906367722077[235] = 0;
   out_1179813906367722077[236] = 0;
   out_1179813906367722077[237] = 0;
   out_1179813906367722077[238] = 0;
   out_1179813906367722077[239] = 0;
   out_1179813906367722077[240] = 0;
   out_1179813906367722077[241] = 0;
   out_1179813906367722077[242] = 0;
   out_1179813906367722077[243] = 0;
   out_1179813906367722077[244] = 0;
   out_1179813906367722077[245] = 0;
   out_1179813906367722077[246] = 0;
   out_1179813906367722077[247] = 1;
   out_1179813906367722077[248] = 0;
   out_1179813906367722077[249] = 0;
   out_1179813906367722077[250] = 0;
   out_1179813906367722077[251] = 0;
   out_1179813906367722077[252] = 0;
   out_1179813906367722077[253] = 0;
   out_1179813906367722077[254] = 0;
   out_1179813906367722077[255] = 0;
   out_1179813906367722077[256] = 0;
   out_1179813906367722077[257] = 0;
   out_1179813906367722077[258] = 0;
   out_1179813906367722077[259] = 0;
   out_1179813906367722077[260] = 0;
   out_1179813906367722077[261] = 0;
   out_1179813906367722077[262] = 0;
   out_1179813906367722077[263] = 0;
   out_1179813906367722077[264] = 0;
   out_1179813906367722077[265] = 0;
   out_1179813906367722077[266] = 1;
   out_1179813906367722077[267] = 0;
   out_1179813906367722077[268] = 0;
   out_1179813906367722077[269] = 0;
   out_1179813906367722077[270] = 0;
   out_1179813906367722077[271] = 0;
   out_1179813906367722077[272] = 0;
   out_1179813906367722077[273] = 0;
   out_1179813906367722077[274] = 0;
   out_1179813906367722077[275] = 0;
   out_1179813906367722077[276] = 0;
   out_1179813906367722077[277] = 0;
   out_1179813906367722077[278] = 0;
   out_1179813906367722077[279] = 0;
   out_1179813906367722077[280] = 0;
   out_1179813906367722077[281] = 0;
   out_1179813906367722077[282] = 0;
   out_1179813906367722077[283] = 0;
   out_1179813906367722077[284] = 0;
   out_1179813906367722077[285] = 1;
   out_1179813906367722077[286] = 0;
   out_1179813906367722077[287] = 0;
   out_1179813906367722077[288] = 0;
   out_1179813906367722077[289] = 0;
   out_1179813906367722077[290] = 0;
   out_1179813906367722077[291] = 0;
   out_1179813906367722077[292] = 0;
   out_1179813906367722077[293] = 0;
   out_1179813906367722077[294] = 0;
   out_1179813906367722077[295] = 0;
   out_1179813906367722077[296] = 0;
   out_1179813906367722077[297] = 0;
   out_1179813906367722077[298] = 0;
   out_1179813906367722077[299] = 0;
   out_1179813906367722077[300] = 0;
   out_1179813906367722077[301] = 0;
   out_1179813906367722077[302] = 0;
   out_1179813906367722077[303] = 0;
   out_1179813906367722077[304] = 1;
   out_1179813906367722077[305] = 0;
   out_1179813906367722077[306] = 0;
   out_1179813906367722077[307] = 0;
   out_1179813906367722077[308] = 0;
   out_1179813906367722077[309] = 0;
   out_1179813906367722077[310] = 0;
   out_1179813906367722077[311] = 0;
   out_1179813906367722077[312] = 0;
   out_1179813906367722077[313] = 0;
   out_1179813906367722077[314] = 0;
   out_1179813906367722077[315] = 0;
   out_1179813906367722077[316] = 0;
   out_1179813906367722077[317] = 0;
   out_1179813906367722077[318] = 0;
   out_1179813906367722077[319] = 0;
   out_1179813906367722077[320] = 0;
   out_1179813906367722077[321] = 0;
   out_1179813906367722077[322] = 0;
   out_1179813906367722077[323] = 1;
}
void h_4(double *state, double *unused, double *out_811738190859178025) {
   out_811738190859178025[0] = state[6] + state[9];
   out_811738190859178025[1] = state[7] + state[10];
   out_811738190859178025[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_4934898983546123914) {
   out_4934898983546123914[0] = 0;
   out_4934898983546123914[1] = 0;
   out_4934898983546123914[2] = 0;
   out_4934898983546123914[3] = 0;
   out_4934898983546123914[4] = 0;
   out_4934898983546123914[5] = 0;
   out_4934898983546123914[6] = 1;
   out_4934898983546123914[7] = 0;
   out_4934898983546123914[8] = 0;
   out_4934898983546123914[9] = 1;
   out_4934898983546123914[10] = 0;
   out_4934898983546123914[11] = 0;
   out_4934898983546123914[12] = 0;
   out_4934898983546123914[13] = 0;
   out_4934898983546123914[14] = 0;
   out_4934898983546123914[15] = 0;
   out_4934898983546123914[16] = 0;
   out_4934898983546123914[17] = 0;
   out_4934898983546123914[18] = 0;
   out_4934898983546123914[19] = 0;
   out_4934898983546123914[20] = 0;
   out_4934898983546123914[21] = 0;
   out_4934898983546123914[22] = 0;
   out_4934898983546123914[23] = 0;
   out_4934898983546123914[24] = 0;
   out_4934898983546123914[25] = 1;
   out_4934898983546123914[26] = 0;
   out_4934898983546123914[27] = 0;
   out_4934898983546123914[28] = 1;
   out_4934898983546123914[29] = 0;
   out_4934898983546123914[30] = 0;
   out_4934898983546123914[31] = 0;
   out_4934898983546123914[32] = 0;
   out_4934898983546123914[33] = 0;
   out_4934898983546123914[34] = 0;
   out_4934898983546123914[35] = 0;
   out_4934898983546123914[36] = 0;
   out_4934898983546123914[37] = 0;
   out_4934898983546123914[38] = 0;
   out_4934898983546123914[39] = 0;
   out_4934898983546123914[40] = 0;
   out_4934898983546123914[41] = 0;
   out_4934898983546123914[42] = 0;
   out_4934898983546123914[43] = 0;
   out_4934898983546123914[44] = 1;
   out_4934898983546123914[45] = 0;
   out_4934898983546123914[46] = 0;
   out_4934898983546123914[47] = 1;
   out_4934898983546123914[48] = 0;
   out_4934898983546123914[49] = 0;
   out_4934898983546123914[50] = 0;
   out_4934898983546123914[51] = 0;
   out_4934898983546123914[52] = 0;
   out_4934898983546123914[53] = 0;
}
void h_10(double *state, double *unused, double *out_7717017472332652873) {
   out_7717017472332652873[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_7717017472332652873[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_7717017472332652873[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_4446025993072192914) {
   out_4446025993072192914[0] = 0;
   out_4446025993072192914[1] = 9.8100000000000005*cos(state[1]);
   out_4446025993072192914[2] = 0;
   out_4446025993072192914[3] = 0;
   out_4446025993072192914[4] = -state[8];
   out_4446025993072192914[5] = state[7];
   out_4446025993072192914[6] = 0;
   out_4446025993072192914[7] = state[5];
   out_4446025993072192914[8] = -state[4];
   out_4446025993072192914[9] = 0;
   out_4446025993072192914[10] = 0;
   out_4446025993072192914[11] = 0;
   out_4446025993072192914[12] = 1;
   out_4446025993072192914[13] = 0;
   out_4446025993072192914[14] = 0;
   out_4446025993072192914[15] = 1;
   out_4446025993072192914[16] = 0;
   out_4446025993072192914[17] = 0;
   out_4446025993072192914[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_4446025993072192914[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_4446025993072192914[20] = 0;
   out_4446025993072192914[21] = state[8];
   out_4446025993072192914[22] = 0;
   out_4446025993072192914[23] = -state[6];
   out_4446025993072192914[24] = -state[5];
   out_4446025993072192914[25] = 0;
   out_4446025993072192914[26] = state[3];
   out_4446025993072192914[27] = 0;
   out_4446025993072192914[28] = 0;
   out_4446025993072192914[29] = 0;
   out_4446025993072192914[30] = 0;
   out_4446025993072192914[31] = 1;
   out_4446025993072192914[32] = 0;
   out_4446025993072192914[33] = 0;
   out_4446025993072192914[34] = 1;
   out_4446025993072192914[35] = 0;
   out_4446025993072192914[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_4446025993072192914[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_4446025993072192914[38] = 0;
   out_4446025993072192914[39] = -state[7];
   out_4446025993072192914[40] = state[6];
   out_4446025993072192914[41] = 0;
   out_4446025993072192914[42] = state[4];
   out_4446025993072192914[43] = -state[3];
   out_4446025993072192914[44] = 0;
   out_4446025993072192914[45] = 0;
   out_4446025993072192914[46] = 0;
   out_4446025993072192914[47] = 0;
   out_4446025993072192914[48] = 0;
   out_4446025993072192914[49] = 0;
   out_4446025993072192914[50] = 1;
   out_4446025993072192914[51] = 0;
   out_4446025993072192914[52] = 0;
   out_4446025993072192914[53] = 1;
}
void h_13(double *state, double *unused, double *out_1298865449565329116) {
   out_1298865449565329116[0] = state[3];
   out_1298865449565329116[1] = state[4];
   out_1298865449565329116[2] = state[5];
}
void H_13(double *state, double *unused, double *out_8147172808878456715) {
   out_8147172808878456715[0] = 0;
   out_8147172808878456715[1] = 0;
   out_8147172808878456715[2] = 0;
   out_8147172808878456715[3] = 1;
   out_8147172808878456715[4] = 0;
   out_8147172808878456715[5] = 0;
   out_8147172808878456715[6] = 0;
   out_8147172808878456715[7] = 0;
   out_8147172808878456715[8] = 0;
   out_8147172808878456715[9] = 0;
   out_8147172808878456715[10] = 0;
   out_8147172808878456715[11] = 0;
   out_8147172808878456715[12] = 0;
   out_8147172808878456715[13] = 0;
   out_8147172808878456715[14] = 0;
   out_8147172808878456715[15] = 0;
   out_8147172808878456715[16] = 0;
   out_8147172808878456715[17] = 0;
   out_8147172808878456715[18] = 0;
   out_8147172808878456715[19] = 0;
   out_8147172808878456715[20] = 0;
   out_8147172808878456715[21] = 0;
   out_8147172808878456715[22] = 1;
   out_8147172808878456715[23] = 0;
   out_8147172808878456715[24] = 0;
   out_8147172808878456715[25] = 0;
   out_8147172808878456715[26] = 0;
   out_8147172808878456715[27] = 0;
   out_8147172808878456715[28] = 0;
   out_8147172808878456715[29] = 0;
   out_8147172808878456715[30] = 0;
   out_8147172808878456715[31] = 0;
   out_8147172808878456715[32] = 0;
   out_8147172808878456715[33] = 0;
   out_8147172808878456715[34] = 0;
   out_8147172808878456715[35] = 0;
   out_8147172808878456715[36] = 0;
   out_8147172808878456715[37] = 0;
   out_8147172808878456715[38] = 0;
   out_8147172808878456715[39] = 0;
   out_8147172808878456715[40] = 0;
   out_8147172808878456715[41] = 1;
   out_8147172808878456715[42] = 0;
   out_8147172808878456715[43] = 0;
   out_8147172808878456715[44] = 0;
   out_8147172808878456715[45] = 0;
   out_8147172808878456715[46] = 0;
   out_8147172808878456715[47] = 0;
   out_8147172808878456715[48] = 0;
   out_8147172808878456715[49] = 0;
   out_8147172808878456715[50] = 0;
   out_8147172808878456715[51] = 0;
   out_8147172808878456715[52] = 0;
   out_8147172808878456715[53] = 0;
}
void h_14(double *state, double *unused, double *out_4548971419222586855) {
   out_4548971419222586855[0] = state[6];
   out_4548971419222586855[1] = state[7];
   out_4548971419222586855[2] = state[8];
}
void H_14(double *state, double *unused, double *out_2546246831733616510) {
   out_2546246831733616510[0] = 0;
   out_2546246831733616510[1] = 0;
   out_2546246831733616510[2] = 0;
   out_2546246831733616510[3] = 0;
   out_2546246831733616510[4] = 0;
   out_2546246831733616510[5] = 0;
   out_2546246831733616510[6] = 1;
   out_2546246831733616510[7] = 0;
   out_2546246831733616510[8] = 0;
   out_2546246831733616510[9] = 0;
   out_2546246831733616510[10] = 0;
   out_2546246831733616510[11] = 0;
   out_2546246831733616510[12] = 0;
   out_2546246831733616510[13] = 0;
   out_2546246831733616510[14] = 0;
   out_2546246831733616510[15] = 0;
   out_2546246831733616510[16] = 0;
   out_2546246831733616510[17] = 0;
   out_2546246831733616510[18] = 0;
   out_2546246831733616510[19] = 0;
   out_2546246831733616510[20] = 0;
   out_2546246831733616510[21] = 0;
   out_2546246831733616510[22] = 0;
   out_2546246831733616510[23] = 0;
   out_2546246831733616510[24] = 0;
   out_2546246831733616510[25] = 1;
   out_2546246831733616510[26] = 0;
   out_2546246831733616510[27] = 0;
   out_2546246831733616510[28] = 0;
   out_2546246831733616510[29] = 0;
   out_2546246831733616510[30] = 0;
   out_2546246831733616510[31] = 0;
   out_2546246831733616510[32] = 0;
   out_2546246831733616510[33] = 0;
   out_2546246831733616510[34] = 0;
   out_2546246831733616510[35] = 0;
   out_2546246831733616510[36] = 0;
   out_2546246831733616510[37] = 0;
   out_2546246831733616510[38] = 0;
   out_2546246831733616510[39] = 0;
   out_2546246831733616510[40] = 0;
   out_2546246831733616510[41] = 0;
   out_2546246831733616510[42] = 0;
   out_2546246831733616510[43] = 0;
   out_2546246831733616510[44] = 1;
   out_2546246831733616510[45] = 0;
   out_2546246831733616510[46] = 0;
   out_2546246831733616510[47] = 0;
   out_2546246831733616510[48] = 0;
   out_2546246831733616510[49] = 0;
   out_2546246831733616510[50] = 0;
   out_2546246831733616510[51] = 0;
   out_2546246831733616510[52] = 0;
   out_2546246831733616510[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_2472986140640899891) {
  err_fun(nom_x, delta_x, out_2472986140640899891);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_8841689384933568813) {
  inv_err_fun(nom_x, true_x, out_8841689384933568813);
}
void pose_H_mod_fun(double *state, double *out_3235265609282151786) {
  H_mod_fun(state, out_3235265609282151786);
}
void pose_f_fun(double *state, double dt, double *out_7431466508695749842) {
  f_fun(state,  dt, out_7431466508695749842);
}
void pose_F_fun(double *state, double dt, double *out_1179813906367722077) {
  F_fun(state,  dt, out_1179813906367722077);
}
void pose_h_4(double *state, double *unused, double *out_811738190859178025) {
  h_4(state, unused, out_811738190859178025);
}
void pose_H_4(double *state, double *unused, double *out_4934898983546123914) {
  H_4(state, unused, out_4934898983546123914);
}
void pose_h_10(double *state, double *unused, double *out_7717017472332652873) {
  h_10(state, unused, out_7717017472332652873);
}
void pose_H_10(double *state, double *unused, double *out_4446025993072192914) {
  H_10(state, unused, out_4446025993072192914);
}
void pose_h_13(double *state, double *unused, double *out_1298865449565329116) {
  h_13(state, unused, out_1298865449565329116);
}
void pose_H_13(double *state, double *unused, double *out_8147172808878456715) {
  H_13(state, unused, out_8147172808878456715);
}
void pose_h_14(double *state, double *unused, double *out_4548971419222586855) {
  h_14(state, unused, out_4548971419222586855);
}
void pose_H_14(double *state, double *unused, double *out_2546246831733616510) {
  H_14(state, unused, out_2546246831733616510);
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
