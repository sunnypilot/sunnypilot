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
void err_fun(double *nom_x, double *delta_x, double *out_5621474113667630645) {
   out_5621474113667630645[0] = delta_x[0] + nom_x[0];
   out_5621474113667630645[1] = delta_x[1] + nom_x[1];
   out_5621474113667630645[2] = delta_x[2] + nom_x[2];
   out_5621474113667630645[3] = delta_x[3] + nom_x[3];
   out_5621474113667630645[4] = delta_x[4] + nom_x[4];
   out_5621474113667630645[5] = delta_x[5] + nom_x[5];
   out_5621474113667630645[6] = delta_x[6] + nom_x[6];
   out_5621474113667630645[7] = delta_x[7] + nom_x[7];
   out_5621474113667630645[8] = delta_x[8] + nom_x[8];
   out_5621474113667630645[9] = delta_x[9] + nom_x[9];
   out_5621474113667630645[10] = delta_x[10] + nom_x[10];
   out_5621474113667630645[11] = delta_x[11] + nom_x[11];
   out_5621474113667630645[12] = delta_x[12] + nom_x[12];
   out_5621474113667630645[13] = delta_x[13] + nom_x[13];
   out_5621474113667630645[14] = delta_x[14] + nom_x[14];
   out_5621474113667630645[15] = delta_x[15] + nom_x[15];
   out_5621474113667630645[16] = delta_x[16] + nom_x[16];
   out_5621474113667630645[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_8376420800544839030) {
   out_8376420800544839030[0] = -nom_x[0] + true_x[0];
   out_8376420800544839030[1] = -nom_x[1] + true_x[1];
   out_8376420800544839030[2] = -nom_x[2] + true_x[2];
   out_8376420800544839030[3] = -nom_x[3] + true_x[3];
   out_8376420800544839030[4] = -nom_x[4] + true_x[4];
   out_8376420800544839030[5] = -nom_x[5] + true_x[5];
   out_8376420800544839030[6] = -nom_x[6] + true_x[6];
   out_8376420800544839030[7] = -nom_x[7] + true_x[7];
   out_8376420800544839030[8] = -nom_x[8] + true_x[8];
   out_8376420800544839030[9] = -nom_x[9] + true_x[9];
   out_8376420800544839030[10] = -nom_x[10] + true_x[10];
   out_8376420800544839030[11] = -nom_x[11] + true_x[11];
   out_8376420800544839030[12] = -nom_x[12] + true_x[12];
   out_8376420800544839030[13] = -nom_x[13] + true_x[13];
   out_8376420800544839030[14] = -nom_x[14] + true_x[14];
   out_8376420800544839030[15] = -nom_x[15] + true_x[15];
   out_8376420800544839030[16] = -nom_x[16] + true_x[16];
   out_8376420800544839030[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_292194850186631956) {
   out_292194850186631956[0] = 1.0;
   out_292194850186631956[1] = 0.0;
   out_292194850186631956[2] = 0.0;
   out_292194850186631956[3] = 0.0;
   out_292194850186631956[4] = 0.0;
   out_292194850186631956[5] = 0.0;
   out_292194850186631956[6] = 0.0;
   out_292194850186631956[7] = 0.0;
   out_292194850186631956[8] = 0.0;
   out_292194850186631956[9] = 0.0;
   out_292194850186631956[10] = 0.0;
   out_292194850186631956[11] = 0.0;
   out_292194850186631956[12] = 0.0;
   out_292194850186631956[13] = 0.0;
   out_292194850186631956[14] = 0.0;
   out_292194850186631956[15] = 0.0;
   out_292194850186631956[16] = 0.0;
   out_292194850186631956[17] = 0.0;
   out_292194850186631956[18] = 0.0;
   out_292194850186631956[19] = 1.0;
   out_292194850186631956[20] = 0.0;
   out_292194850186631956[21] = 0.0;
   out_292194850186631956[22] = 0.0;
   out_292194850186631956[23] = 0.0;
   out_292194850186631956[24] = 0.0;
   out_292194850186631956[25] = 0.0;
   out_292194850186631956[26] = 0.0;
   out_292194850186631956[27] = 0.0;
   out_292194850186631956[28] = 0.0;
   out_292194850186631956[29] = 0.0;
   out_292194850186631956[30] = 0.0;
   out_292194850186631956[31] = 0.0;
   out_292194850186631956[32] = 0.0;
   out_292194850186631956[33] = 0.0;
   out_292194850186631956[34] = 0.0;
   out_292194850186631956[35] = 0.0;
   out_292194850186631956[36] = 0.0;
   out_292194850186631956[37] = 0.0;
   out_292194850186631956[38] = 1.0;
   out_292194850186631956[39] = 0.0;
   out_292194850186631956[40] = 0.0;
   out_292194850186631956[41] = 0.0;
   out_292194850186631956[42] = 0.0;
   out_292194850186631956[43] = 0.0;
   out_292194850186631956[44] = 0.0;
   out_292194850186631956[45] = 0.0;
   out_292194850186631956[46] = 0.0;
   out_292194850186631956[47] = 0.0;
   out_292194850186631956[48] = 0.0;
   out_292194850186631956[49] = 0.0;
   out_292194850186631956[50] = 0.0;
   out_292194850186631956[51] = 0.0;
   out_292194850186631956[52] = 0.0;
   out_292194850186631956[53] = 0.0;
   out_292194850186631956[54] = 0.0;
   out_292194850186631956[55] = 0.0;
   out_292194850186631956[56] = 0.0;
   out_292194850186631956[57] = 1.0;
   out_292194850186631956[58] = 0.0;
   out_292194850186631956[59] = 0.0;
   out_292194850186631956[60] = 0.0;
   out_292194850186631956[61] = 0.0;
   out_292194850186631956[62] = 0.0;
   out_292194850186631956[63] = 0.0;
   out_292194850186631956[64] = 0.0;
   out_292194850186631956[65] = 0.0;
   out_292194850186631956[66] = 0.0;
   out_292194850186631956[67] = 0.0;
   out_292194850186631956[68] = 0.0;
   out_292194850186631956[69] = 0.0;
   out_292194850186631956[70] = 0.0;
   out_292194850186631956[71] = 0.0;
   out_292194850186631956[72] = 0.0;
   out_292194850186631956[73] = 0.0;
   out_292194850186631956[74] = 0.0;
   out_292194850186631956[75] = 0.0;
   out_292194850186631956[76] = 1.0;
   out_292194850186631956[77] = 0.0;
   out_292194850186631956[78] = 0.0;
   out_292194850186631956[79] = 0.0;
   out_292194850186631956[80] = 0.0;
   out_292194850186631956[81] = 0.0;
   out_292194850186631956[82] = 0.0;
   out_292194850186631956[83] = 0.0;
   out_292194850186631956[84] = 0.0;
   out_292194850186631956[85] = 0.0;
   out_292194850186631956[86] = 0.0;
   out_292194850186631956[87] = 0.0;
   out_292194850186631956[88] = 0.0;
   out_292194850186631956[89] = 0.0;
   out_292194850186631956[90] = 0.0;
   out_292194850186631956[91] = 0.0;
   out_292194850186631956[92] = 0.0;
   out_292194850186631956[93] = 0.0;
   out_292194850186631956[94] = 0.0;
   out_292194850186631956[95] = 1.0;
   out_292194850186631956[96] = 0.0;
   out_292194850186631956[97] = 0.0;
   out_292194850186631956[98] = 0.0;
   out_292194850186631956[99] = 0.0;
   out_292194850186631956[100] = 0.0;
   out_292194850186631956[101] = 0.0;
   out_292194850186631956[102] = 0.0;
   out_292194850186631956[103] = 0.0;
   out_292194850186631956[104] = 0.0;
   out_292194850186631956[105] = 0.0;
   out_292194850186631956[106] = 0.0;
   out_292194850186631956[107] = 0.0;
   out_292194850186631956[108] = 0.0;
   out_292194850186631956[109] = 0.0;
   out_292194850186631956[110] = 0.0;
   out_292194850186631956[111] = 0.0;
   out_292194850186631956[112] = 0.0;
   out_292194850186631956[113] = 0.0;
   out_292194850186631956[114] = 1.0;
   out_292194850186631956[115] = 0.0;
   out_292194850186631956[116] = 0.0;
   out_292194850186631956[117] = 0.0;
   out_292194850186631956[118] = 0.0;
   out_292194850186631956[119] = 0.0;
   out_292194850186631956[120] = 0.0;
   out_292194850186631956[121] = 0.0;
   out_292194850186631956[122] = 0.0;
   out_292194850186631956[123] = 0.0;
   out_292194850186631956[124] = 0.0;
   out_292194850186631956[125] = 0.0;
   out_292194850186631956[126] = 0.0;
   out_292194850186631956[127] = 0.0;
   out_292194850186631956[128] = 0.0;
   out_292194850186631956[129] = 0.0;
   out_292194850186631956[130] = 0.0;
   out_292194850186631956[131] = 0.0;
   out_292194850186631956[132] = 0.0;
   out_292194850186631956[133] = 1.0;
   out_292194850186631956[134] = 0.0;
   out_292194850186631956[135] = 0.0;
   out_292194850186631956[136] = 0.0;
   out_292194850186631956[137] = 0.0;
   out_292194850186631956[138] = 0.0;
   out_292194850186631956[139] = 0.0;
   out_292194850186631956[140] = 0.0;
   out_292194850186631956[141] = 0.0;
   out_292194850186631956[142] = 0.0;
   out_292194850186631956[143] = 0.0;
   out_292194850186631956[144] = 0.0;
   out_292194850186631956[145] = 0.0;
   out_292194850186631956[146] = 0.0;
   out_292194850186631956[147] = 0.0;
   out_292194850186631956[148] = 0.0;
   out_292194850186631956[149] = 0.0;
   out_292194850186631956[150] = 0.0;
   out_292194850186631956[151] = 0.0;
   out_292194850186631956[152] = 1.0;
   out_292194850186631956[153] = 0.0;
   out_292194850186631956[154] = 0.0;
   out_292194850186631956[155] = 0.0;
   out_292194850186631956[156] = 0.0;
   out_292194850186631956[157] = 0.0;
   out_292194850186631956[158] = 0.0;
   out_292194850186631956[159] = 0.0;
   out_292194850186631956[160] = 0.0;
   out_292194850186631956[161] = 0.0;
   out_292194850186631956[162] = 0.0;
   out_292194850186631956[163] = 0.0;
   out_292194850186631956[164] = 0.0;
   out_292194850186631956[165] = 0.0;
   out_292194850186631956[166] = 0.0;
   out_292194850186631956[167] = 0.0;
   out_292194850186631956[168] = 0.0;
   out_292194850186631956[169] = 0.0;
   out_292194850186631956[170] = 0.0;
   out_292194850186631956[171] = 1.0;
   out_292194850186631956[172] = 0.0;
   out_292194850186631956[173] = 0.0;
   out_292194850186631956[174] = 0.0;
   out_292194850186631956[175] = 0.0;
   out_292194850186631956[176] = 0.0;
   out_292194850186631956[177] = 0.0;
   out_292194850186631956[178] = 0.0;
   out_292194850186631956[179] = 0.0;
   out_292194850186631956[180] = 0.0;
   out_292194850186631956[181] = 0.0;
   out_292194850186631956[182] = 0.0;
   out_292194850186631956[183] = 0.0;
   out_292194850186631956[184] = 0.0;
   out_292194850186631956[185] = 0.0;
   out_292194850186631956[186] = 0.0;
   out_292194850186631956[187] = 0.0;
   out_292194850186631956[188] = 0.0;
   out_292194850186631956[189] = 0.0;
   out_292194850186631956[190] = 1.0;
   out_292194850186631956[191] = 0.0;
   out_292194850186631956[192] = 0.0;
   out_292194850186631956[193] = 0.0;
   out_292194850186631956[194] = 0.0;
   out_292194850186631956[195] = 0.0;
   out_292194850186631956[196] = 0.0;
   out_292194850186631956[197] = 0.0;
   out_292194850186631956[198] = 0.0;
   out_292194850186631956[199] = 0.0;
   out_292194850186631956[200] = 0.0;
   out_292194850186631956[201] = 0.0;
   out_292194850186631956[202] = 0.0;
   out_292194850186631956[203] = 0.0;
   out_292194850186631956[204] = 0.0;
   out_292194850186631956[205] = 0.0;
   out_292194850186631956[206] = 0.0;
   out_292194850186631956[207] = 0.0;
   out_292194850186631956[208] = 0.0;
   out_292194850186631956[209] = 1.0;
   out_292194850186631956[210] = 0.0;
   out_292194850186631956[211] = 0.0;
   out_292194850186631956[212] = 0.0;
   out_292194850186631956[213] = 0.0;
   out_292194850186631956[214] = 0.0;
   out_292194850186631956[215] = 0.0;
   out_292194850186631956[216] = 0.0;
   out_292194850186631956[217] = 0.0;
   out_292194850186631956[218] = 0.0;
   out_292194850186631956[219] = 0.0;
   out_292194850186631956[220] = 0.0;
   out_292194850186631956[221] = 0.0;
   out_292194850186631956[222] = 0.0;
   out_292194850186631956[223] = 0.0;
   out_292194850186631956[224] = 0.0;
   out_292194850186631956[225] = 0.0;
   out_292194850186631956[226] = 0.0;
   out_292194850186631956[227] = 0.0;
   out_292194850186631956[228] = 1.0;
   out_292194850186631956[229] = 0.0;
   out_292194850186631956[230] = 0.0;
   out_292194850186631956[231] = 0.0;
   out_292194850186631956[232] = 0.0;
   out_292194850186631956[233] = 0.0;
   out_292194850186631956[234] = 0.0;
   out_292194850186631956[235] = 0.0;
   out_292194850186631956[236] = 0.0;
   out_292194850186631956[237] = 0.0;
   out_292194850186631956[238] = 0.0;
   out_292194850186631956[239] = 0.0;
   out_292194850186631956[240] = 0.0;
   out_292194850186631956[241] = 0.0;
   out_292194850186631956[242] = 0.0;
   out_292194850186631956[243] = 0.0;
   out_292194850186631956[244] = 0.0;
   out_292194850186631956[245] = 0.0;
   out_292194850186631956[246] = 0.0;
   out_292194850186631956[247] = 1.0;
   out_292194850186631956[248] = 0.0;
   out_292194850186631956[249] = 0.0;
   out_292194850186631956[250] = 0.0;
   out_292194850186631956[251] = 0.0;
   out_292194850186631956[252] = 0.0;
   out_292194850186631956[253] = 0.0;
   out_292194850186631956[254] = 0.0;
   out_292194850186631956[255] = 0.0;
   out_292194850186631956[256] = 0.0;
   out_292194850186631956[257] = 0.0;
   out_292194850186631956[258] = 0.0;
   out_292194850186631956[259] = 0.0;
   out_292194850186631956[260] = 0.0;
   out_292194850186631956[261] = 0.0;
   out_292194850186631956[262] = 0.0;
   out_292194850186631956[263] = 0.0;
   out_292194850186631956[264] = 0.0;
   out_292194850186631956[265] = 0.0;
   out_292194850186631956[266] = 1.0;
   out_292194850186631956[267] = 0.0;
   out_292194850186631956[268] = 0.0;
   out_292194850186631956[269] = 0.0;
   out_292194850186631956[270] = 0.0;
   out_292194850186631956[271] = 0.0;
   out_292194850186631956[272] = 0.0;
   out_292194850186631956[273] = 0.0;
   out_292194850186631956[274] = 0.0;
   out_292194850186631956[275] = 0.0;
   out_292194850186631956[276] = 0.0;
   out_292194850186631956[277] = 0.0;
   out_292194850186631956[278] = 0.0;
   out_292194850186631956[279] = 0.0;
   out_292194850186631956[280] = 0.0;
   out_292194850186631956[281] = 0.0;
   out_292194850186631956[282] = 0.0;
   out_292194850186631956[283] = 0.0;
   out_292194850186631956[284] = 0.0;
   out_292194850186631956[285] = 1.0;
   out_292194850186631956[286] = 0.0;
   out_292194850186631956[287] = 0.0;
   out_292194850186631956[288] = 0.0;
   out_292194850186631956[289] = 0.0;
   out_292194850186631956[290] = 0.0;
   out_292194850186631956[291] = 0.0;
   out_292194850186631956[292] = 0.0;
   out_292194850186631956[293] = 0.0;
   out_292194850186631956[294] = 0.0;
   out_292194850186631956[295] = 0.0;
   out_292194850186631956[296] = 0.0;
   out_292194850186631956[297] = 0.0;
   out_292194850186631956[298] = 0.0;
   out_292194850186631956[299] = 0.0;
   out_292194850186631956[300] = 0.0;
   out_292194850186631956[301] = 0.0;
   out_292194850186631956[302] = 0.0;
   out_292194850186631956[303] = 0.0;
   out_292194850186631956[304] = 1.0;
   out_292194850186631956[305] = 0.0;
   out_292194850186631956[306] = 0.0;
   out_292194850186631956[307] = 0.0;
   out_292194850186631956[308] = 0.0;
   out_292194850186631956[309] = 0.0;
   out_292194850186631956[310] = 0.0;
   out_292194850186631956[311] = 0.0;
   out_292194850186631956[312] = 0.0;
   out_292194850186631956[313] = 0.0;
   out_292194850186631956[314] = 0.0;
   out_292194850186631956[315] = 0.0;
   out_292194850186631956[316] = 0.0;
   out_292194850186631956[317] = 0.0;
   out_292194850186631956[318] = 0.0;
   out_292194850186631956[319] = 0.0;
   out_292194850186631956[320] = 0.0;
   out_292194850186631956[321] = 0.0;
   out_292194850186631956[322] = 0.0;
   out_292194850186631956[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_2327831408431343154) {
   out_2327831408431343154[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_2327831408431343154[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_2327831408431343154[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_2327831408431343154[3] = dt*state[12] + state[3];
   out_2327831408431343154[4] = dt*state[13] + state[4];
   out_2327831408431343154[5] = dt*state[14] + state[5];
   out_2327831408431343154[6] = state[6];
   out_2327831408431343154[7] = state[7];
   out_2327831408431343154[8] = state[8];
   out_2327831408431343154[9] = state[9];
   out_2327831408431343154[10] = state[10];
   out_2327831408431343154[11] = state[11];
   out_2327831408431343154[12] = state[12];
   out_2327831408431343154[13] = state[13];
   out_2327831408431343154[14] = state[14];
   out_2327831408431343154[15] = state[15];
   out_2327831408431343154[16] = state[16];
   out_2327831408431343154[17] = state[17];
}
void F_fun(double *state, double dt, double *out_2902314189160867415) {
   out_2902314189160867415[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2902314189160867415[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2902314189160867415[2] = 0;
   out_2902314189160867415[3] = 0;
   out_2902314189160867415[4] = 0;
   out_2902314189160867415[5] = 0;
   out_2902314189160867415[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2902314189160867415[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2902314189160867415[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2902314189160867415[9] = 0;
   out_2902314189160867415[10] = 0;
   out_2902314189160867415[11] = 0;
   out_2902314189160867415[12] = 0;
   out_2902314189160867415[13] = 0;
   out_2902314189160867415[14] = 0;
   out_2902314189160867415[15] = 0;
   out_2902314189160867415[16] = 0;
   out_2902314189160867415[17] = 0;
   out_2902314189160867415[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2902314189160867415[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2902314189160867415[20] = 0;
   out_2902314189160867415[21] = 0;
   out_2902314189160867415[22] = 0;
   out_2902314189160867415[23] = 0;
   out_2902314189160867415[24] = 0;
   out_2902314189160867415[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2902314189160867415[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2902314189160867415[27] = 0;
   out_2902314189160867415[28] = 0;
   out_2902314189160867415[29] = 0;
   out_2902314189160867415[30] = 0;
   out_2902314189160867415[31] = 0;
   out_2902314189160867415[32] = 0;
   out_2902314189160867415[33] = 0;
   out_2902314189160867415[34] = 0;
   out_2902314189160867415[35] = 0;
   out_2902314189160867415[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2902314189160867415[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2902314189160867415[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2902314189160867415[39] = 0;
   out_2902314189160867415[40] = 0;
   out_2902314189160867415[41] = 0;
   out_2902314189160867415[42] = 0;
   out_2902314189160867415[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2902314189160867415[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2902314189160867415[45] = 0;
   out_2902314189160867415[46] = 0;
   out_2902314189160867415[47] = 0;
   out_2902314189160867415[48] = 0;
   out_2902314189160867415[49] = 0;
   out_2902314189160867415[50] = 0;
   out_2902314189160867415[51] = 0;
   out_2902314189160867415[52] = 0;
   out_2902314189160867415[53] = 0;
   out_2902314189160867415[54] = 0;
   out_2902314189160867415[55] = 0;
   out_2902314189160867415[56] = 0;
   out_2902314189160867415[57] = 1;
   out_2902314189160867415[58] = 0;
   out_2902314189160867415[59] = 0;
   out_2902314189160867415[60] = 0;
   out_2902314189160867415[61] = 0;
   out_2902314189160867415[62] = 0;
   out_2902314189160867415[63] = 0;
   out_2902314189160867415[64] = 0;
   out_2902314189160867415[65] = 0;
   out_2902314189160867415[66] = dt;
   out_2902314189160867415[67] = 0;
   out_2902314189160867415[68] = 0;
   out_2902314189160867415[69] = 0;
   out_2902314189160867415[70] = 0;
   out_2902314189160867415[71] = 0;
   out_2902314189160867415[72] = 0;
   out_2902314189160867415[73] = 0;
   out_2902314189160867415[74] = 0;
   out_2902314189160867415[75] = 0;
   out_2902314189160867415[76] = 1;
   out_2902314189160867415[77] = 0;
   out_2902314189160867415[78] = 0;
   out_2902314189160867415[79] = 0;
   out_2902314189160867415[80] = 0;
   out_2902314189160867415[81] = 0;
   out_2902314189160867415[82] = 0;
   out_2902314189160867415[83] = 0;
   out_2902314189160867415[84] = 0;
   out_2902314189160867415[85] = dt;
   out_2902314189160867415[86] = 0;
   out_2902314189160867415[87] = 0;
   out_2902314189160867415[88] = 0;
   out_2902314189160867415[89] = 0;
   out_2902314189160867415[90] = 0;
   out_2902314189160867415[91] = 0;
   out_2902314189160867415[92] = 0;
   out_2902314189160867415[93] = 0;
   out_2902314189160867415[94] = 0;
   out_2902314189160867415[95] = 1;
   out_2902314189160867415[96] = 0;
   out_2902314189160867415[97] = 0;
   out_2902314189160867415[98] = 0;
   out_2902314189160867415[99] = 0;
   out_2902314189160867415[100] = 0;
   out_2902314189160867415[101] = 0;
   out_2902314189160867415[102] = 0;
   out_2902314189160867415[103] = 0;
   out_2902314189160867415[104] = dt;
   out_2902314189160867415[105] = 0;
   out_2902314189160867415[106] = 0;
   out_2902314189160867415[107] = 0;
   out_2902314189160867415[108] = 0;
   out_2902314189160867415[109] = 0;
   out_2902314189160867415[110] = 0;
   out_2902314189160867415[111] = 0;
   out_2902314189160867415[112] = 0;
   out_2902314189160867415[113] = 0;
   out_2902314189160867415[114] = 1;
   out_2902314189160867415[115] = 0;
   out_2902314189160867415[116] = 0;
   out_2902314189160867415[117] = 0;
   out_2902314189160867415[118] = 0;
   out_2902314189160867415[119] = 0;
   out_2902314189160867415[120] = 0;
   out_2902314189160867415[121] = 0;
   out_2902314189160867415[122] = 0;
   out_2902314189160867415[123] = 0;
   out_2902314189160867415[124] = 0;
   out_2902314189160867415[125] = 0;
   out_2902314189160867415[126] = 0;
   out_2902314189160867415[127] = 0;
   out_2902314189160867415[128] = 0;
   out_2902314189160867415[129] = 0;
   out_2902314189160867415[130] = 0;
   out_2902314189160867415[131] = 0;
   out_2902314189160867415[132] = 0;
   out_2902314189160867415[133] = 1;
   out_2902314189160867415[134] = 0;
   out_2902314189160867415[135] = 0;
   out_2902314189160867415[136] = 0;
   out_2902314189160867415[137] = 0;
   out_2902314189160867415[138] = 0;
   out_2902314189160867415[139] = 0;
   out_2902314189160867415[140] = 0;
   out_2902314189160867415[141] = 0;
   out_2902314189160867415[142] = 0;
   out_2902314189160867415[143] = 0;
   out_2902314189160867415[144] = 0;
   out_2902314189160867415[145] = 0;
   out_2902314189160867415[146] = 0;
   out_2902314189160867415[147] = 0;
   out_2902314189160867415[148] = 0;
   out_2902314189160867415[149] = 0;
   out_2902314189160867415[150] = 0;
   out_2902314189160867415[151] = 0;
   out_2902314189160867415[152] = 1;
   out_2902314189160867415[153] = 0;
   out_2902314189160867415[154] = 0;
   out_2902314189160867415[155] = 0;
   out_2902314189160867415[156] = 0;
   out_2902314189160867415[157] = 0;
   out_2902314189160867415[158] = 0;
   out_2902314189160867415[159] = 0;
   out_2902314189160867415[160] = 0;
   out_2902314189160867415[161] = 0;
   out_2902314189160867415[162] = 0;
   out_2902314189160867415[163] = 0;
   out_2902314189160867415[164] = 0;
   out_2902314189160867415[165] = 0;
   out_2902314189160867415[166] = 0;
   out_2902314189160867415[167] = 0;
   out_2902314189160867415[168] = 0;
   out_2902314189160867415[169] = 0;
   out_2902314189160867415[170] = 0;
   out_2902314189160867415[171] = 1;
   out_2902314189160867415[172] = 0;
   out_2902314189160867415[173] = 0;
   out_2902314189160867415[174] = 0;
   out_2902314189160867415[175] = 0;
   out_2902314189160867415[176] = 0;
   out_2902314189160867415[177] = 0;
   out_2902314189160867415[178] = 0;
   out_2902314189160867415[179] = 0;
   out_2902314189160867415[180] = 0;
   out_2902314189160867415[181] = 0;
   out_2902314189160867415[182] = 0;
   out_2902314189160867415[183] = 0;
   out_2902314189160867415[184] = 0;
   out_2902314189160867415[185] = 0;
   out_2902314189160867415[186] = 0;
   out_2902314189160867415[187] = 0;
   out_2902314189160867415[188] = 0;
   out_2902314189160867415[189] = 0;
   out_2902314189160867415[190] = 1;
   out_2902314189160867415[191] = 0;
   out_2902314189160867415[192] = 0;
   out_2902314189160867415[193] = 0;
   out_2902314189160867415[194] = 0;
   out_2902314189160867415[195] = 0;
   out_2902314189160867415[196] = 0;
   out_2902314189160867415[197] = 0;
   out_2902314189160867415[198] = 0;
   out_2902314189160867415[199] = 0;
   out_2902314189160867415[200] = 0;
   out_2902314189160867415[201] = 0;
   out_2902314189160867415[202] = 0;
   out_2902314189160867415[203] = 0;
   out_2902314189160867415[204] = 0;
   out_2902314189160867415[205] = 0;
   out_2902314189160867415[206] = 0;
   out_2902314189160867415[207] = 0;
   out_2902314189160867415[208] = 0;
   out_2902314189160867415[209] = 1;
   out_2902314189160867415[210] = 0;
   out_2902314189160867415[211] = 0;
   out_2902314189160867415[212] = 0;
   out_2902314189160867415[213] = 0;
   out_2902314189160867415[214] = 0;
   out_2902314189160867415[215] = 0;
   out_2902314189160867415[216] = 0;
   out_2902314189160867415[217] = 0;
   out_2902314189160867415[218] = 0;
   out_2902314189160867415[219] = 0;
   out_2902314189160867415[220] = 0;
   out_2902314189160867415[221] = 0;
   out_2902314189160867415[222] = 0;
   out_2902314189160867415[223] = 0;
   out_2902314189160867415[224] = 0;
   out_2902314189160867415[225] = 0;
   out_2902314189160867415[226] = 0;
   out_2902314189160867415[227] = 0;
   out_2902314189160867415[228] = 1;
   out_2902314189160867415[229] = 0;
   out_2902314189160867415[230] = 0;
   out_2902314189160867415[231] = 0;
   out_2902314189160867415[232] = 0;
   out_2902314189160867415[233] = 0;
   out_2902314189160867415[234] = 0;
   out_2902314189160867415[235] = 0;
   out_2902314189160867415[236] = 0;
   out_2902314189160867415[237] = 0;
   out_2902314189160867415[238] = 0;
   out_2902314189160867415[239] = 0;
   out_2902314189160867415[240] = 0;
   out_2902314189160867415[241] = 0;
   out_2902314189160867415[242] = 0;
   out_2902314189160867415[243] = 0;
   out_2902314189160867415[244] = 0;
   out_2902314189160867415[245] = 0;
   out_2902314189160867415[246] = 0;
   out_2902314189160867415[247] = 1;
   out_2902314189160867415[248] = 0;
   out_2902314189160867415[249] = 0;
   out_2902314189160867415[250] = 0;
   out_2902314189160867415[251] = 0;
   out_2902314189160867415[252] = 0;
   out_2902314189160867415[253] = 0;
   out_2902314189160867415[254] = 0;
   out_2902314189160867415[255] = 0;
   out_2902314189160867415[256] = 0;
   out_2902314189160867415[257] = 0;
   out_2902314189160867415[258] = 0;
   out_2902314189160867415[259] = 0;
   out_2902314189160867415[260] = 0;
   out_2902314189160867415[261] = 0;
   out_2902314189160867415[262] = 0;
   out_2902314189160867415[263] = 0;
   out_2902314189160867415[264] = 0;
   out_2902314189160867415[265] = 0;
   out_2902314189160867415[266] = 1;
   out_2902314189160867415[267] = 0;
   out_2902314189160867415[268] = 0;
   out_2902314189160867415[269] = 0;
   out_2902314189160867415[270] = 0;
   out_2902314189160867415[271] = 0;
   out_2902314189160867415[272] = 0;
   out_2902314189160867415[273] = 0;
   out_2902314189160867415[274] = 0;
   out_2902314189160867415[275] = 0;
   out_2902314189160867415[276] = 0;
   out_2902314189160867415[277] = 0;
   out_2902314189160867415[278] = 0;
   out_2902314189160867415[279] = 0;
   out_2902314189160867415[280] = 0;
   out_2902314189160867415[281] = 0;
   out_2902314189160867415[282] = 0;
   out_2902314189160867415[283] = 0;
   out_2902314189160867415[284] = 0;
   out_2902314189160867415[285] = 1;
   out_2902314189160867415[286] = 0;
   out_2902314189160867415[287] = 0;
   out_2902314189160867415[288] = 0;
   out_2902314189160867415[289] = 0;
   out_2902314189160867415[290] = 0;
   out_2902314189160867415[291] = 0;
   out_2902314189160867415[292] = 0;
   out_2902314189160867415[293] = 0;
   out_2902314189160867415[294] = 0;
   out_2902314189160867415[295] = 0;
   out_2902314189160867415[296] = 0;
   out_2902314189160867415[297] = 0;
   out_2902314189160867415[298] = 0;
   out_2902314189160867415[299] = 0;
   out_2902314189160867415[300] = 0;
   out_2902314189160867415[301] = 0;
   out_2902314189160867415[302] = 0;
   out_2902314189160867415[303] = 0;
   out_2902314189160867415[304] = 1;
   out_2902314189160867415[305] = 0;
   out_2902314189160867415[306] = 0;
   out_2902314189160867415[307] = 0;
   out_2902314189160867415[308] = 0;
   out_2902314189160867415[309] = 0;
   out_2902314189160867415[310] = 0;
   out_2902314189160867415[311] = 0;
   out_2902314189160867415[312] = 0;
   out_2902314189160867415[313] = 0;
   out_2902314189160867415[314] = 0;
   out_2902314189160867415[315] = 0;
   out_2902314189160867415[316] = 0;
   out_2902314189160867415[317] = 0;
   out_2902314189160867415[318] = 0;
   out_2902314189160867415[319] = 0;
   out_2902314189160867415[320] = 0;
   out_2902314189160867415[321] = 0;
   out_2902314189160867415[322] = 0;
   out_2902314189160867415[323] = 1;
}
void h_4(double *state, double *unused, double *out_2220733665087531115) {
   out_2220733665087531115[0] = state[6] + state[9];
   out_2220733665087531115[1] = state[7] + state[10];
   out_2220733665087531115[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_8652166815871189386) {
   out_8652166815871189386[0] = 0;
   out_8652166815871189386[1] = 0;
   out_8652166815871189386[2] = 0;
   out_8652166815871189386[3] = 0;
   out_8652166815871189386[4] = 0;
   out_8652166815871189386[5] = 0;
   out_8652166815871189386[6] = 1;
   out_8652166815871189386[7] = 0;
   out_8652166815871189386[8] = 0;
   out_8652166815871189386[9] = 1;
   out_8652166815871189386[10] = 0;
   out_8652166815871189386[11] = 0;
   out_8652166815871189386[12] = 0;
   out_8652166815871189386[13] = 0;
   out_8652166815871189386[14] = 0;
   out_8652166815871189386[15] = 0;
   out_8652166815871189386[16] = 0;
   out_8652166815871189386[17] = 0;
   out_8652166815871189386[18] = 0;
   out_8652166815871189386[19] = 0;
   out_8652166815871189386[20] = 0;
   out_8652166815871189386[21] = 0;
   out_8652166815871189386[22] = 0;
   out_8652166815871189386[23] = 0;
   out_8652166815871189386[24] = 0;
   out_8652166815871189386[25] = 1;
   out_8652166815871189386[26] = 0;
   out_8652166815871189386[27] = 0;
   out_8652166815871189386[28] = 1;
   out_8652166815871189386[29] = 0;
   out_8652166815871189386[30] = 0;
   out_8652166815871189386[31] = 0;
   out_8652166815871189386[32] = 0;
   out_8652166815871189386[33] = 0;
   out_8652166815871189386[34] = 0;
   out_8652166815871189386[35] = 0;
   out_8652166815871189386[36] = 0;
   out_8652166815871189386[37] = 0;
   out_8652166815871189386[38] = 0;
   out_8652166815871189386[39] = 0;
   out_8652166815871189386[40] = 0;
   out_8652166815871189386[41] = 0;
   out_8652166815871189386[42] = 0;
   out_8652166815871189386[43] = 0;
   out_8652166815871189386[44] = 1;
   out_8652166815871189386[45] = 0;
   out_8652166815871189386[46] = 0;
   out_8652166815871189386[47] = 1;
   out_8652166815871189386[48] = 0;
   out_8652166815871189386[49] = 0;
   out_8652166815871189386[50] = 0;
   out_8652166815871189386[51] = 0;
   out_8652166815871189386[52] = 0;
   out_8652166815871189386[53] = 0;
}
void h_10(double *state, double *unused, double *out_2278973249649808307) {
   out_2278973249649808307[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_2278973249649808307[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_2278973249649808307[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_3973756178603066474) {
   out_3973756178603066474[0] = 0;
   out_3973756178603066474[1] = 9.8100000000000005*cos(state[1]);
   out_3973756178603066474[2] = 0;
   out_3973756178603066474[3] = 0;
   out_3973756178603066474[4] = -state[8];
   out_3973756178603066474[5] = state[7];
   out_3973756178603066474[6] = 0;
   out_3973756178603066474[7] = state[5];
   out_3973756178603066474[8] = -state[4];
   out_3973756178603066474[9] = 0;
   out_3973756178603066474[10] = 0;
   out_3973756178603066474[11] = 0;
   out_3973756178603066474[12] = 1;
   out_3973756178603066474[13] = 0;
   out_3973756178603066474[14] = 0;
   out_3973756178603066474[15] = 1;
   out_3973756178603066474[16] = 0;
   out_3973756178603066474[17] = 0;
   out_3973756178603066474[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_3973756178603066474[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_3973756178603066474[20] = 0;
   out_3973756178603066474[21] = state[8];
   out_3973756178603066474[22] = 0;
   out_3973756178603066474[23] = -state[6];
   out_3973756178603066474[24] = -state[5];
   out_3973756178603066474[25] = 0;
   out_3973756178603066474[26] = state[3];
   out_3973756178603066474[27] = 0;
   out_3973756178603066474[28] = 0;
   out_3973756178603066474[29] = 0;
   out_3973756178603066474[30] = 0;
   out_3973756178603066474[31] = 1;
   out_3973756178603066474[32] = 0;
   out_3973756178603066474[33] = 0;
   out_3973756178603066474[34] = 1;
   out_3973756178603066474[35] = 0;
   out_3973756178603066474[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_3973756178603066474[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_3973756178603066474[38] = 0;
   out_3973756178603066474[39] = -state[7];
   out_3973756178603066474[40] = state[6];
   out_3973756178603066474[41] = 0;
   out_3973756178603066474[42] = state[4];
   out_3973756178603066474[43] = -state[3];
   out_3973756178603066474[44] = 0;
   out_3973756178603066474[45] = 0;
   out_3973756178603066474[46] = 0;
   out_3973756178603066474[47] = 0;
   out_3973756178603066474[48] = 0;
   out_3973756178603066474[49] = 0;
   out_3973756178603066474[50] = 1;
   out_3973756178603066474[51] = 0;
   out_3973756178603066474[52] = 0;
   out_3973756178603066474[53] = 1;
}
void h_13(double *state, double *unused, double *out_1388314889092538134) {
   out_1388314889092538134[0] = state[3];
   out_1388314889092538134[1] = state[4];
   out_1388314889092538134[2] = state[5];
}
void H_13(double *state, double *unused, double *out_5439892990538856585) {
   out_5439892990538856585[0] = 0;
   out_5439892990538856585[1] = 0;
   out_5439892990538856585[2] = 0;
   out_5439892990538856585[3] = 1;
   out_5439892990538856585[4] = 0;
   out_5439892990538856585[5] = 0;
   out_5439892990538856585[6] = 0;
   out_5439892990538856585[7] = 0;
   out_5439892990538856585[8] = 0;
   out_5439892990538856585[9] = 0;
   out_5439892990538856585[10] = 0;
   out_5439892990538856585[11] = 0;
   out_5439892990538856585[12] = 0;
   out_5439892990538856585[13] = 0;
   out_5439892990538856585[14] = 0;
   out_5439892990538856585[15] = 0;
   out_5439892990538856585[16] = 0;
   out_5439892990538856585[17] = 0;
   out_5439892990538856585[18] = 0;
   out_5439892990538856585[19] = 0;
   out_5439892990538856585[20] = 0;
   out_5439892990538856585[21] = 0;
   out_5439892990538856585[22] = 1;
   out_5439892990538856585[23] = 0;
   out_5439892990538856585[24] = 0;
   out_5439892990538856585[25] = 0;
   out_5439892990538856585[26] = 0;
   out_5439892990538856585[27] = 0;
   out_5439892990538856585[28] = 0;
   out_5439892990538856585[29] = 0;
   out_5439892990538856585[30] = 0;
   out_5439892990538856585[31] = 0;
   out_5439892990538856585[32] = 0;
   out_5439892990538856585[33] = 0;
   out_5439892990538856585[34] = 0;
   out_5439892990538856585[35] = 0;
   out_5439892990538856585[36] = 0;
   out_5439892990538856585[37] = 0;
   out_5439892990538856585[38] = 0;
   out_5439892990538856585[39] = 0;
   out_5439892990538856585[40] = 0;
   out_5439892990538856585[41] = 1;
   out_5439892990538856585[42] = 0;
   out_5439892990538856585[43] = 0;
   out_5439892990538856585[44] = 0;
   out_5439892990538856585[45] = 0;
   out_5439892990538856585[46] = 0;
   out_5439892990538856585[47] = 0;
   out_5439892990538856585[48] = 0;
   out_5439892990538856585[49] = 0;
   out_5439892990538856585[50] = 0;
   out_5439892990538856585[51] = 0;
   out_5439892990538856585[52] = 0;
   out_5439892990538856585[53] = 0;
}
void h_14(double *state, double *unused, double *out_2662480544770330541) {
   out_2662480544770330541[0] = state[6];
   out_2662480544770330541[1] = state[7];
   out_2662480544770330541[2] = state[8];
}
void H_14(double *state, double *unused, double *out_4688925959531704857) {
   out_4688925959531704857[0] = 0;
   out_4688925959531704857[1] = 0;
   out_4688925959531704857[2] = 0;
   out_4688925959531704857[3] = 0;
   out_4688925959531704857[4] = 0;
   out_4688925959531704857[5] = 0;
   out_4688925959531704857[6] = 1;
   out_4688925959531704857[7] = 0;
   out_4688925959531704857[8] = 0;
   out_4688925959531704857[9] = 0;
   out_4688925959531704857[10] = 0;
   out_4688925959531704857[11] = 0;
   out_4688925959531704857[12] = 0;
   out_4688925959531704857[13] = 0;
   out_4688925959531704857[14] = 0;
   out_4688925959531704857[15] = 0;
   out_4688925959531704857[16] = 0;
   out_4688925959531704857[17] = 0;
   out_4688925959531704857[18] = 0;
   out_4688925959531704857[19] = 0;
   out_4688925959531704857[20] = 0;
   out_4688925959531704857[21] = 0;
   out_4688925959531704857[22] = 0;
   out_4688925959531704857[23] = 0;
   out_4688925959531704857[24] = 0;
   out_4688925959531704857[25] = 1;
   out_4688925959531704857[26] = 0;
   out_4688925959531704857[27] = 0;
   out_4688925959531704857[28] = 0;
   out_4688925959531704857[29] = 0;
   out_4688925959531704857[30] = 0;
   out_4688925959531704857[31] = 0;
   out_4688925959531704857[32] = 0;
   out_4688925959531704857[33] = 0;
   out_4688925959531704857[34] = 0;
   out_4688925959531704857[35] = 0;
   out_4688925959531704857[36] = 0;
   out_4688925959531704857[37] = 0;
   out_4688925959531704857[38] = 0;
   out_4688925959531704857[39] = 0;
   out_4688925959531704857[40] = 0;
   out_4688925959531704857[41] = 0;
   out_4688925959531704857[42] = 0;
   out_4688925959531704857[43] = 0;
   out_4688925959531704857[44] = 1;
   out_4688925959531704857[45] = 0;
   out_4688925959531704857[46] = 0;
   out_4688925959531704857[47] = 0;
   out_4688925959531704857[48] = 0;
   out_4688925959531704857[49] = 0;
   out_4688925959531704857[50] = 0;
   out_4688925959531704857[51] = 0;
   out_4688925959531704857[52] = 0;
   out_4688925959531704857[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_5621474113667630645) {
  err_fun(nom_x, delta_x, out_5621474113667630645);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_8376420800544839030) {
  inv_err_fun(nom_x, true_x, out_8376420800544839030);
}
void pose_H_mod_fun(double *state, double *out_292194850186631956) {
  H_mod_fun(state, out_292194850186631956);
}
void pose_f_fun(double *state, double dt, double *out_2327831408431343154) {
  f_fun(state,  dt, out_2327831408431343154);
}
void pose_F_fun(double *state, double dt, double *out_2902314189160867415) {
  F_fun(state,  dt, out_2902314189160867415);
}
void pose_h_4(double *state, double *unused, double *out_2220733665087531115) {
  h_4(state, unused, out_2220733665087531115);
}
void pose_H_4(double *state, double *unused, double *out_8652166815871189386) {
  H_4(state, unused, out_8652166815871189386);
}
void pose_h_10(double *state, double *unused, double *out_2278973249649808307) {
  h_10(state, unused, out_2278973249649808307);
}
void pose_H_10(double *state, double *unused, double *out_3973756178603066474) {
  H_10(state, unused, out_3973756178603066474);
}
void pose_h_13(double *state, double *unused, double *out_1388314889092538134) {
  h_13(state, unused, out_1388314889092538134);
}
void pose_H_13(double *state, double *unused, double *out_5439892990538856585) {
  H_13(state, unused, out_5439892990538856585);
}
void pose_h_14(double *state, double *unused, double *out_2662480544770330541) {
  h_14(state, unused, out_2662480544770330541);
}
void pose_H_14(double *state, double *unused, double *out_4688925959531704857) {
  H_14(state, unused, out_4688925959531704857);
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
