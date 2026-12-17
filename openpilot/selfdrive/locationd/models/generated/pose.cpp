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
void err_fun(double *nom_x, double *delta_x, double *out_705359616218612747) {
   out_705359616218612747[0] = delta_x[0] + nom_x[0];
   out_705359616218612747[1] = delta_x[1] + nom_x[1];
   out_705359616218612747[2] = delta_x[2] + nom_x[2];
   out_705359616218612747[3] = delta_x[3] + nom_x[3];
   out_705359616218612747[4] = delta_x[4] + nom_x[4];
   out_705359616218612747[5] = delta_x[5] + nom_x[5];
   out_705359616218612747[6] = delta_x[6] + nom_x[6];
   out_705359616218612747[7] = delta_x[7] + nom_x[7];
   out_705359616218612747[8] = delta_x[8] + nom_x[8];
   out_705359616218612747[9] = delta_x[9] + nom_x[9];
   out_705359616218612747[10] = delta_x[10] + nom_x[10];
   out_705359616218612747[11] = delta_x[11] + nom_x[11];
   out_705359616218612747[12] = delta_x[12] + nom_x[12];
   out_705359616218612747[13] = delta_x[13] + nom_x[13];
   out_705359616218612747[14] = delta_x[14] + nom_x[14];
   out_705359616218612747[15] = delta_x[15] + nom_x[15];
   out_705359616218612747[16] = delta_x[16] + nom_x[16];
   out_705359616218612747[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_5760620970478963215) {
   out_5760620970478963215[0] = -nom_x[0] + true_x[0];
   out_5760620970478963215[1] = -nom_x[1] + true_x[1];
   out_5760620970478963215[2] = -nom_x[2] + true_x[2];
   out_5760620970478963215[3] = -nom_x[3] + true_x[3];
   out_5760620970478963215[4] = -nom_x[4] + true_x[4];
   out_5760620970478963215[5] = -nom_x[5] + true_x[5];
   out_5760620970478963215[6] = -nom_x[6] + true_x[6];
   out_5760620970478963215[7] = -nom_x[7] + true_x[7];
   out_5760620970478963215[8] = -nom_x[8] + true_x[8];
   out_5760620970478963215[9] = -nom_x[9] + true_x[9];
   out_5760620970478963215[10] = -nom_x[10] + true_x[10];
   out_5760620970478963215[11] = -nom_x[11] + true_x[11];
   out_5760620970478963215[12] = -nom_x[12] + true_x[12];
   out_5760620970478963215[13] = -nom_x[13] + true_x[13];
   out_5760620970478963215[14] = -nom_x[14] + true_x[14];
   out_5760620970478963215[15] = -nom_x[15] + true_x[15];
   out_5760620970478963215[16] = -nom_x[16] + true_x[16];
   out_5760620970478963215[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_42187015010369244) {
   out_42187015010369244[0] = 1.0;
   out_42187015010369244[1] = 0.0;
   out_42187015010369244[2] = 0.0;
   out_42187015010369244[3] = 0.0;
   out_42187015010369244[4] = 0.0;
   out_42187015010369244[5] = 0.0;
   out_42187015010369244[6] = 0.0;
   out_42187015010369244[7] = 0.0;
   out_42187015010369244[8] = 0.0;
   out_42187015010369244[9] = 0.0;
   out_42187015010369244[10] = 0.0;
   out_42187015010369244[11] = 0.0;
   out_42187015010369244[12] = 0.0;
   out_42187015010369244[13] = 0.0;
   out_42187015010369244[14] = 0.0;
   out_42187015010369244[15] = 0.0;
   out_42187015010369244[16] = 0.0;
   out_42187015010369244[17] = 0.0;
   out_42187015010369244[18] = 0.0;
   out_42187015010369244[19] = 1.0;
   out_42187015010369244[20] = 0.0;
   out_42187015010369244[21] = 0.0;
   out_42187015010369244[22] = 0.0;
   out_42187015010369244[23] = 0.0;
   out_42187015010369244[24] = 0.0;
   out_42187015010369244[25] = 0.0;
   out_42187015010369244[26] = 0.0;
   out_42187015010369244[27] = 0.0;
   out_42187015010369244[28] = 0.0;
   out_42187015010369244[29] = 0.0;
   out_42187015010369244[30] = 0.0;
   out_42187015010369244[31] = 0.0;
   out_42187015010369244[32] = 0.0;
   out_42187015010369244[33] = 0.0;
   out_42187015010369244[34] = 0.0;
   out_42187015010369244[35] = 0.0;
   out_42187015010369244[36] = 0.0;
   out_42187015010369244[37] = 0.0;
   out_42187015010369244[38] = 1.0;
   out_42187015010369244[39] = 0.0;
   out_42187015010369244[40] = 0.0;
   out_42187015010369244[41] = 0.0;
   out_42187015010369244[42] = 0.0;
   out_42187015010369244[43] = 0.0;
   out_42187015010369244[44] = 0.0;
   out_42187015010369244[45] = 0.0;
   out_42187015010369244[46] = 0.0;
   out_42187015010369244[47] = 0.0;
   out_42187015010369244[48] = 0.0;
   out_42187015010369244[49] = 0.0;
   out_42187015010369244[50] = 0.0;
   out_42187015010369244[51] = 0.0;
   out_42187015010369244[52] = 0.0;
   out_42187015010369244[53] = 0.0;
   out_42187015010369244[54] = 0.0;
   out_42187015010369244[55] = 0.0;
   out_42187015010369244[56] = 0.0;
   out_42187015010369244[57] = 1.0;
   out_42187015010369244[58] = 0.0;
   out_42187015010369244[59] = 0.0;
   out_42187015010369244[60] = 0.0;
   out_42187015010369244[61] = 0.0;
   out_42187015010369244[62] = 0.0;
   out_42187015010369244[63] = 0.0;
   out_42187015010369244[64] = 0.0;
   out_42187015010369244[65] = 0.0;
   out_42187015010369244[66] = 0.0;
   out_42187015010369244[67] = 0.0;
   out_42187015010369244[68] = 0.0;
   out_42187015010369244[69] = 0.0;
   out_42187015010369244[70] = 0.0;
   out_42187015010369244[71] = 0.0;
   out_42187015010369244[72] = 0.0;
   out_42187015010369244[73] = 0.0;
   out_42187015010369244[74] = 0.0;
   out_42187015010369244[75] = 0.0;
   out_42187015010369244[76] = 1.0;
   out_42187015010369244[77] = 0.0;
   out_42187015010369244[78] = 0.0;
   out_42187015010369244[79] = 0.0;
   out_42187015010369244[80] = 0.0;
   out_42187015010369244[81] = 0.0;
   out_42187015010369244[82] = 0.0;
   out_42187015010369244[83] = 0.0;
   out_42187015010369244[84] = 0.0;
   out_42187015010369244[85] = 0.0;
   out_42187015010369244[86] = 0.0;
   out_42187015010369244[87] = 0.0;
   out_42187015010369244[88] = 0.0;
   out_42187015010369244[89] = 0.0;
   out_42187015010369244[90] = 0.0;
   out_42187015010369244[91] = 0.0;
   out_42187015010369244[92] = 0.0;
   out_42187015010369244[93] = 0.0;
   out_42187015010369244[94] = 0.0;
   out_42187015010369244[95] = 1.0;
   out_42187015010369244[96] = 0.0;
   out_42187015010369244[97] = 0.0;
   out_42187015010369244[98] = 0.0;
   out_42187015010369244[99] = 0.0;
   out_42187015010369244[100] = 0.0;
   out_42187015010369244[101] = 0.0;
   out_42187015010369244[102] = 0.0;
   out_42187015010369244[103] = 0.0;
   out_42187015010369244[104] = 0.0;
   out_42187015010369244[105] = 0.0;
   out_42187015010369244[106] = 0.0;
   out_42187015010369244[107] = 0.0;
   out_42187015010369244[108] = 0.0;
   out_42187015010369244[109] = 0.0;
   out_42187015010369244[110] = 0.0;
   out_42187015010369244[111] = 0.0;
   out_42187015010369244[112] = 0.0;
   out_42187015010369244[113] = 0.0;
   out_42187015010369244[114] = 1.0;
   out_42187015010369244[115] = 0.0;
   out_42187015010369244[116] = 0.0;
   out_42187015010369244[117] = 0.0;
   out_42187015010369244[118] = 0.0;
   out_42187015010369244[119] = 0.0;
   out_42187015010369244[120] = 0.0;
   out_42187015010369244[121] = 0.0;
   out_42187015010369244[122] = 0.0;
   out_42187015010369244[123] = 0.0;
   out_42187015010369244[124] = 0.0;
   out_42187015010369244[125] = 0.0;
   out_42187015010369244[126] = 0.0;
   out_42187015010369244[127] = 0.0;
   out_42187015010369244[128] = 0.0;
   out_42187015010369244[129] = 0.0;
   out_42187015010369244[130] = 0.0;
   out_42187015010369244[131] = 0.0;
   out_42187015010369244[132] = 0.0;
   out_42187015010369244[133] = 1.0;
   out_42187015010369244[134] = 0.0;
   out_42187015010369244[135] = 0.0;
   out_42187015010369244[136] = 0.0;
   out_42187015010369244[137] = 0.0;
   out_42187015010369244[138] = 0.0;
   out_42187015010369244[139] = 0.0;
   out_42187015010369244[140] = 0.0;
   out_42187015010369244[141] = 0.0;
   out_42187015010369244[142] = 0.0;
   out_42187015010369244[143] = 0.0;
   out_42187015010369244[144] = 0.0;
   out_42187015010369244[145] = 0.0;
   out_42187015010369244[146] = 0.0;
   out_42187015010369244[147] = 0.0;
   out_42187015010369244[148] = 0.0;
   out_42187015010369244[149] = 0.0;
   out_42187015010369244[150] = 0.0;
   out_42187015010369244[151] = 0.0;
   out_42187015010369244[152] = 1.0;
   out_42187015010369244[153] = 0.0;
   out_42187015010369244[154] = 0.0;
   out_42187015010369244[155] = 0.0;
   out_42187015010369244[156] = 0.0;
   out_42187015010369244[157] = 0.0;
   out_42187015010369244[158] = 0.0;
   out_42187015010369244[159] = 0.0;
   out_42187015010369244[160] = 0.0;
   out_42187015010369244[161] = 0.0;
   out_42187015010369244[162] = 0.0;
   out_42187015010369244[163] = 0.0;
   out_42187015010369244[164] = 0.0;
   out_42187015010369244[165] = 0.0;
   out_42187015010369244[166] = 0.0;
   out_42187015010369244[167] = 0.0;
   out_42187015010369244[168] = 0.0;
   out_42187015010369244[169] = 0.0;
   out_42187015010369244[170] = 0.0;
   out_42187015010369244[171] = 1.0;
   out_42187015010369244[172] = 0.0;
   out_42187015010369244[173] = 0.0;
   out_42187015010369244[174] = 0.0;
   out_42187015010369244[175] = 0.0;
   out_42187015010369244[176] = 0.0;
   out_42187015010369244[177] = 0.0;
   out_42187015010369244[178] = 0.0;
   out_42187015010369244[179] = 0.0;
   out_42187015010369244[180] = 0.0;
   out_42187015010369244[181] = 0.0;
   out_42187015010369244[182] = 0.0;
   out_42187015010369244[183] = 0.0;
   out_42187015010369244[184] = 0.0;
   out_42187015010369244[185] = 0.0;
   out_42187015010369244[186] = 0.0;
   out_42187015010369244[187] = 0.0;
   out_42187015010369244[188] = 0.0;
   out_42187015010369244[189] = 0.0;
   out_42187015010369244[190] = 1.0;
   out_42187015010369244[191] = 0.0;
   out_42187015010369244[192] = 0.0;
   out_42187015010369244[193] = 0.0;
   out_42187015010369244[194] = 0.0;
   out_42187015010369244[195] = 0.0;
   out_42187015010369244[196] = 0.0;
   out_42187015010369244[197] = 0.0;
   out_42187015010369244[198] = 0.0;
   out_42187015010369244[199] = 0.0;
   out_42187015010369244[200] = 0.0;
   out_42187015010369244[201] = 0.0;
   out_42187015010369244[202] = 0.0;
   out_42187015010369244[203] = 0.0;
   out_42187015010369244[204] = 0.0;
   out_42187015010369244[205] = 0.0;
   out_42187015010369244[206] = 0.0;
   out_42187015010369244[207] = 0.0;
   out_42187015010369244[208] = 0.0;
   out_42187015010369244[209] = 1.0;
   out_42187015010369244[210] = 0.0;
   out_42187015010369244[211] = 0.0;
   out_42187015010369244[212] = 0.0;
   out_42187015010369244[213] = 0.0;
   out_42187015010369244[214] = 0.0;
   out_42187015010369244[215] = 0.0;
   out_42187015010369244[216] = 0.0;
   out_42187015010369244[217] = 0.0;
   out_42187015010369244[218] = 0.0;
   out_42187015010369244[219] = 0.0;
   out_42187015010369244[220] = 0.0;
   out_42187015010369244[221] = 0.0;
   out_42187015010369244[222] = 0.0;
   out_42187015010369244[223] = 0.0;
   out_42187015010369244[224] = 0.0;
   out_42187015010369244[225] = 0.0;
   out_42187015010369244[226] = 0.0;
   out_42187015010369244[227] = 0.0;
   out_42187015010369244[228] = 1.0;
   out_42187015010369244[229] = 0.0;
   out_42187015010369244[230] = 0.0;
   out_42187015010369244[231] = 0.0;
   out_42187015010369244[232] = 0.0;
   out_42187015010369244[233] = 0.0;
   out_42187015010369244[234] = 0.0;
   out_42187015010369244[235] = 0.0;
   out_42187015010369244[236] = 0.0;
   out_42187015010369244[237] = 0.0;
   out_42187015010369244[238] = 0.0;
   out_42187015010369244[239] = 0.0;
   out_42187015010369244[240] = 0.0;
   out_42187015010369244[241] = 0.0;
   out_42187015010369244[242] = 0.0;
   out_42187015010369244[243] = 0.0;
   out_42187015010369244[244] = 0.0;
   out_42187015010369244[245] = 0.0;
   out_42187015010369244[246] = 0.0;
   out_42187015010369244[247] = 1.0;
   out_42187015010369244[248] = 0.0;
   out_42187015010369244[249] = 0.0;
   out_42187015010369244[250] = 0.0;
   out_42187015010369244[251] = 0.0;
   out_42187015010369244[252] = 0.0;
   out_42187015010369244[253] = 0.0;
   out_42187015010369244[254] = 0.0;
   out_42187015010369244[255] = 0.0;
   out_42187015010369244[256] = 0.0;
   out_42187015010369244[257] = 0.0;
   out_42187015010369244[258] = 0.0;
   out_42187015010369244[259] = 0.0;
   out_42187015010369244[260] = 0.0;
   out_42187015010369244[261] = 0.0;
   out_42187015010369244[262] = 0.0;
   out_42187015010369244[263] = 0.0;
   out_42187015010369244[264] = 0.0;
   out_42187015010369244[265] = 0.0;
   out_42187015010369244[266] = 1.0;
   out_42187015010369244[267] = 0.0;
   out_42187015010369244[268] = 0.0;
   out_42187015010369244[269] = 0.0;
   out_42187015010369244[270] = 0.0;
   out_42187015010369244[271] = 0.0;
   out_42187015010369244[272] = 0.0;
   out_42187015010369244[273] = 0.0;
   out_42187015010369244[274] = 0.0;
   out_42187015010369244[275] = 0.0;
   out_42187015010369244[276] = 0.0;
   out_42187015010369244[277] = 0.0;
   out_42187015010369244[278] = 0.0;
   out_42187015010369244[279] = 0.0;
   out_42187015010369244[280] = 0.0;
   out_42187015010369244[281] = 0.0;
   out_42187015010369244[282] = 0.0;
   out_42187015010369244[283] = 0.0;
   out_42187015010369244[284] = 0.0;
   out_42187015010369244[285] = 1.0;
   out_42187015010369244[286] = 0.0;
   out_42187015010369244[287] = 0.0;
   out_42187015010369244[288] = 0.0;
   out_42187015010369244[289] = 0.0;
   out_42187015010369244[290] = 0.0;
   out_42187015010369244[291] = 0.0;
   out_42187015010369244[292] = 0.0;
   out_42187015010369244[293] = 0.0;
   out_42187015010369244[294] = 0.0;
   out_42187015010369244[295] = 0.0;
   out_42187015010369244[296] = 0.0;
   out_42187015010369244[297] = 0.0;
   out_42187015010369244[298] = 0.0;
   out_42187015010369244[299] = 0.0;
   out_42187015010369244[300] = 0.0;
   out_42187015010369244[301] = 0.0;
   out_42187015010369244[302] = 0.0;
   out_42187015010369244[303] = 0.0;
   out_42187015010369244[304] = 1.0;
   out_42187015010369244[305] = 0.0;
   out_42187015010369244[306] = 0.0;
   out_42187015010369244[307] = 0.0;
   out_42187015010369244[308] = 0.0;
   out_42187015010369244[309] = 0.0;
   out_42187015010369244[310] = 0.0;
   out_42187015010369244[311] = 0.0;
   out_42187015010369244[312] = 0.0;
   out_42187015010369244[313] = 0.0;
   out_42187015010369244[314] = 0.0;
   out_42187015010369244[315] = 0.0;
   out_42187015010369244[316] = 0.0;
   out_42187015010369244[317] = 0.0;
   out_42187015010369244[318] = 0.0;
   out_42187015010369244[319] = 0.0;
   out_42187015010369244[320] = 0.0;
   out_42187015010369244[321] = 0.0;
   out_42187015010369244[322] = 0.0;
   out_42187015010369244[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_8343667058164137028) {
   out_8343667058164137028[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_8343667058164137028[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_8343667058164137028[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_8343667058164137028[3] = dt*state[12] + state[3];
   out_8343667058164137028[4] = dt*state[13] + state[4];
   out_8343667058164137028[5] = dt*state[14] + state[5];
   out_8343667058164137028[6] = state[6];
   out_8343667058164137028[7] = state[7];
   out_8343667058164137028[8] = state[8];
   out_8343667058164137028[9] = state[9];
   out_8343667058164137028[10] = state[10];
   out_8343667058164137028[11] = state[11];
   out_8343667058164137028[12] = state[12];
   out_8343667058164137028[13] = state[13];
   out_8343667058164137028[14] = state[14];
   out_8343667058164137028[15] = state[15];
   out_8343667058164137028[16] = state[16];
   out_8343667058164137028[17] = state[17];
}
void F_fun(double *state, double dt, double *out_1034673942754552680) {
   out_1034673942754552680[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1034673942754552680[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1034673942754552680[2] = 0;
   out_1034673942754552680[3] = 0;
   out_1034673942754552680[4] = 0;
   out_1034673942754552680[5] = 0;
   out_1034673942754552680[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1034673942754552680[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1034673942754552680[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1034673942754552680[9] = 0;
   out_1034673942754552680[10] = 0;
   out_1034673942754552680[11] = 0;
   out_1034673942754552680[12] = 0;
   out_1034673942754552680[13] = 0;
   out_1034673942754552680[14] = 0;
   out_1034673942754552680[15] = 0;
   out_1034673942754552680[16] = 0;
   out_1034673942754552680[17] = 0;
   out_1034673942754552680[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1034673942754552680[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1034673942754552680[20] = 0;
   out_1034673942754552680[21] = 0;
   out_1034673942754552680[22] = 0;
   out_1034673942754552680[23] = 0;
   out_1034673942754552680[24] = 0;
   out_1034673942754552680[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1034673942754552680[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1034673942754552680[27] = 0;
   out_1034673942754552680[28] = 0;
   out_1034673942754552680[29] = 0;
   out_1034673942754552680[30] = 0;
   out_1034673942754552680[31] = 0;
   out_1034673942754552680[32] = 0;
   out_1034673942754552680[33] = 0;
   out_1034673942754552680[34] = 0;
   out_1034673942754552680[35] = 0;
   out_1034673942754552680[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1034673942754552680[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1034673942754552680[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1034673942754552680[39] = 0;
   out_1034673942754552680[40] = 0;
   out_1034673942754552680[41] = 0;
   out_1034673942754552680[42] = 0;
   out_1034673942754552680[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1034673942754552680[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1034673942754552680[45] = 0;
   out_1034673942754552680[46] = 0;
   out_1034673942754552680[47] = 0;
   out_1034673942754552680[48] = 0;
   out_1034673942754552680[49] = 0;
   out_1034673942754552680[50] = 0;
   out_1034673942754552680[51] = 0;
   out_1034673942754552680[52] = 0;
   out_1034673942754552680[53] = 0;
   out_1034673942754552680[54] = 0;
   out_1034673942754552680[55] = 0;
   out_1034673942754552680[56] = 0;
   out_1034673942754552680[57] = 1;
   out_1034673942754552680[58] = 0;
   out_1034673942754552680[59] = 0;
   out_1034673942754552680[60] = 0;
   out_1034673942754552680[61] = 0;
   out_1034673942754552680[62] = 0;
   out_1034673942754552680[63] = 0;
   out_1034673942754552680[64] = 0;
   out_1034673942754552680[65] = 0;
   out_1034673942754552680[66] = dt;
   out_1034673942754552680[67] = 0;
   out_1034673942754552680[68] = 0;
   out_1034673942754552680[69] = 0;
   out_1034673942754552680[70] = 0;
   out_1034673942754552680[71] = 0;
   out_1034673942754552680[72] = 0;
   out_1034673942754552680[73] = 0;
   out_1034673942754552680[74] = 0;
   out_1034673942754552680[75] = 0;
   out_1034673942754552680[76] = 1;
   out_1034673942754552680[77] = 0;
   out_1034673942754552680[78] = 0;
   out_1034673942754552680[79] = 0;
   out_1034673942754552680[80] = 0;
   out_1034673942754552680[81] = 0;
   out_1034673942754552680[82] = 0;
   out_1034673942754552680[83] = 0;
   out_1034673942754552680[84] = 0;
   out_1034673942754552680[85] = dt;
   out_1034673942754552680[86] = 0;
   out_1034673942754552680[87] = 0;
   out_1034673942754552680[88] = 0;
   out_1034673942754552680[89] = 0;
   out_1034673942754552680[90] = 0;
   out_1034673942754552680[91] = 0;
   out_1034673942754552680[92] = 0;
   out_1034673942754552680[93] = 0;
   out_1034673942754552680[94] = 0;
   out_1034673942754552680[95] = 1;
   out_1034673942754552680[96] = 0;
   out_1034673942754552680[97] = 0;
   out_1034673942754552680[98] = 0;
   out_1034673942754552680[99] = 0;
   out_1034673942754552680[100] = 0;
   out_1034673942754552680[101] = 0;
   out_1034673942754552680[102] = 0;
   out_1034673942754552680[103] = 0;
   out_1034673942754552680[104] = dt;
   out_1034673942754552680[105] = 0;
   out_1034673942754552680[106] = 0;
   out_1034673942754552680[107] = 0;
   out_1034673942754552680[108] = 0;
   out_1034673942754552680[109] = 0;
   out_1034673942754552680[110] = 0;
   out_1034673942754552680[111] = 0;
   out_1034673942754552680[112] = 0;
   out_1034673942754552680[113] = 0;
   out_1034673942754552680[114] = 1;
   out_1034673942754552680[115] = 0;
   out_1034673942754552680[116] = 0;
   out_1034673942754552680[117] = 0;
   out_1034673942754552680[118] = 0;
   out_1034673942754552680[119] = 0;
   out_1034673942754552680[120] = 0;
   out_1034673942754552680[121] = 0;
   out_1034673942754552680[122] = 0;
   out_1034673942754552680[123] = 0;
   out_1034673942754552680[124] = 0;
   out_1034673942754552680[125] = 0;
   out_1034673942754552680[126] = 0;
   out_1034673942754552680[127] = 0;
   out_1034673942754552680[128] = 0;
   out_1034673942754552680[129] = 0;
   out_1034673942754552680[130] = 0;
   out_1034673942754552680[131] = 0;
   out_1034673942754552680[132] = 0;
   out_1034673942754552680[133] = 1;
   out_1034673942754552680[134] = 0;
   out_1034673942754552680[135] = 0;
   out_1034673942754552680[136] = 0;
   out_1034673942754552680[137] = 0;
   out_1034673942754552680[138] = 0;
   out_1034673942754552680[139] = 0;
   out_1034673942754552680[140] = 0;
   out_1034673942754552680[141] = 0;
   out_1034673942754552680[142] = 0;
   out_1034673942754552680[143] = 0;
   out_1034673942754552680[144] = 0;
   out_1034673942754552680[145] = 0;
   out_1034673942754552680[146] = 0;
   out_1034673942754552680[147] = 0;
   out_1034673942754552680[148] = 0;
   out_1034673942754552680[149] = 0;
   out_1034673942754552680[150] = 0;
   out_1034673942754552680[151] = 0;
   out_1034673942754552680[152] = 1;
   out_1034673942754552680[153] = 0;
   out_1034673942754552680[154] = 0;
   out_1034673942754552680[155] = 0;
   out_1034673942754552680[156] = 0;
   out_1034673942754552680[157] = 0;
   out_1034673942754552680[158] = 0;
   out_1034673942754552680[159] = 0;
   out_1034673942754552680[160] = 0;
   out_1034673942754552680[161] = 0;
   out_1034673942754552680[162] = 0;
   out_1034673942754552680[163] = 0;
   out_1034673942754552680[164] = 0;
   out_1034673942754552680[165] = 0;
   out_1034673942754552680[166] = 0;
   out_1034673942754552680[167] = 0;
   out_1034673942754552680[168] = 0;
   out_1034673942754552680[169] = 0;
   out_1034673942754552680[170] = 0;
   out_1034673942754552680[171] = 1;
   out_1034673942754552680[172] = 0;
   out_1034673942754552680[173] = 0;
   out_1034673942754552680[174] = 0;
   out_1034673942754552680[175] = 0;
   out_1034673942754552680[176] = 0;
   out_1034673942754552680[177] = 0;
   out_1034673942754552680[178] = 0;
   out_1034673942754552680[179] = 0;
   out_1034673942754552680[180] = 0;
   out_1034673942754552680[181] = 0;
   out_1034673942754552680[182] = 0;
   out_1034673942754552680[183] = 0;
   out_1034673942754552680[184] = 0;
   out_1034673942754552680[185] = 0;
   out_1034673942754552680[186] = 0;
   out_1034673942754552680[187] = 0;
   out_1034673942754552680[188] = 0;
   out_1034673942754552680[189] = 0;
   out_1034673942754552680[190] = 1;
   out_1034673942754552680[191] = 0;
   out_1034673942754552680[192] = 0;
   out_1034673942754552680[193] = 0;
   out_1034673942754552680[194] = 0;
   out_1034673942754552680[195] = 0;
   out_1034673942754552680[196] = 0;
   out_1034673942754552680[197] = 0;
   out_1034673942754552680[198] = 0;
   out_1034673942754552680[199] = 0;
   out_1034673942754552680[200] = 0;
   out_1034673942754552680[201] = 0;
   out_1034673942754552680[202] = 0;
   out_1034673942754552680[203] = 0;
   out_1034673942754552680[204] = 0;
   out_1034673942754552680[205] = 0;
   out_1034673942754552680[206] = 0;
   out_1034673942754552680[207] = 0;
   out_1034673942754552680[208] = 0;
   out_1034673942754552680[209] = 1;
   out_1034673942754552680[210] = 0;
   out_1034673942754552680[211] = 0;
   out_1034673942754552680[212] = 0;
   out_1034673942754552680[213] = 0;
   out_1034673942754552680[214] = 0;
   out_1034673942754552680[215] = 0;
   out_1034673942754552680[216] = 0;
   out_1034673942754552680[217] = 0;
   out_1034673942754552680[218] = 0;
   out_1034673942754552680[219] = 0;
   out_1034673942754552680[220] = 0;
   out_1034673942754552680[221] = 0;
   out_1034673942754552680[222] = 0;
   out_1034673942754552680[223] = 0;
   out_1034673942754552680[224] = 0;
   out_1034673942754552680[225] = 0;
   out_1034673942754552680[226] = 0;
   out_1034673942754552680[227] = 0;
   out_1034673942754552680[228] = 1;
   out_1034673942754552680[229] = 0;
   out_1034673942754552680[230] = 0;
   out_1034673942754552680[231] = 0;
   out_1034673942754552680[232] = 0;
   out_1034673942754552680[233] = 0;
   out_1034673942754552680[234] = 0;
   out_1034673942754552680[235] = 0;
   out_1034673942754552680[236] = 0;
   out_1034673942754552680[237] = 0;
   out_1034673942754552680[238] = 0;
   out_1034673942754552680[239] = 0;
   out_1034673942754552680[240] = 0;
   out_1034673942754552680[241] = 0;
   out_1034673942754552680[242] = 0;
   out_1034673942754552680[243] = 0;
   out_1034673942754552680[244] = 0;
   out_1034673942754552680[245] = 0;
   out_1034673942754552680[246] = 0;
   out_1034673942754552680[247] = 1;
   out_1034673942754552680[248] = 0;
   out_1034673942754552680[249] = 0;
   out_1034673942754552680[250] = 0;
   out_1034673942754552680[251] = 0;
   out_1034673942754552680[252] = 0;
   out_1034673942754552680[253] = 0;
   out_1034673942754552680[254] = 0;
   out_1034673942754552680[255] = 0;
   out_1034673942754552680[256] = 0;
   out_1034673942754552680[257] = 0;
   out_1034673942754552680[258] = 0;
   out_1034673942754552680[259] = 0;
   out_1034673942754552680[260] = 0;
   out_1034673942754552680[261] = 0;
   out_1034673942754552680[262] = 0;
   out_1034673942754552680[263] = 0;
   out_1034673942754552680[264] = 0;
   out_1034673942754552680[265] = 0;
   out_1034673942754552680[266] = 1;
   out_1034673942754552680[267] = 0;
   out_1034673942754552680[268] = 0;
   out_1034673942754552680[269] = 0;
   out_1034673942754552680[270] = 0;
   out_1034673942754552680[271] = 0;
   out_1034673942754552680[272] = 0;
   out_1034673942754552680[273] = 0;
   out_1034673942754552680[274] = 0;
   out_1034673942754552680[275] = 0;
   out_1034673942754552680[276] = 0;
   out_1034673942754552680[277] = 0;
   out_1034673942754552680[278] = 0;
   out_1034673942754552680[279] = 0;
   out_1034673942754552680[280] = 0;
   out_1034673942754552680[281] = 0;
   out_1034673942754552680[282] = 0;
   out_1034673942754552680[283] = 0;
   out_1034673942754552680[284] = 0;
   out_1034673942754552680[285] = 1;
   out_1034673942754552680[286] = 0;
   out_1034673942754552680[287] = 0;
   out_1034673942754552680[288] = 0;
   out_1034673942754552680[289] = 0;
   out_1034673942754552680[290] = 0;
   out_1034673942754552680[291] = 0;
   out_1034673942754552680[292] = 0;
   out_1034673942754552680[293] = 0;
   out_1034673942754552680[294] = 0;
   out_1034673942754552680[295] = 0;
   out_1034673942754552680[296] = 0;
   out_1034673942754552680[297] = 0;
   out_1034673942754552680[298] = 0;
   out_1034673942754552680[299] = 0;
   out_1034673942754552680[300] = 0;
   out_1034673942754552680[301] = 0;
   out_1034673942754552680[302] = 0;
   out_1034673942754552680[303] = 0;
   out_1034673942754552680[304] = 1;
   out_1034673942754552680[305] = 0;
   out_1034673942754552680[306] = 0;
   out_1034673942754552680[307] = 0;
   out_1034673942754552680[308] = 0;
   out_1034673942754552680[309] = 0;
   out_1034673942754552680[310] = 0;
   out_1034673942754552680[311] = 0;
   out_1034673942754552680[312] = 0;
   out_1034673942754552680[313] = 0;
   out_1034673942754552680[314] = 0;
   out_1034673942754552680[315] = 0;
   out_1034673942754552680[316] = 0;
   out_1034673942754552680[317] = 0;
   out_1034673942754552680[318] = 0;
   out_1034673942754552680[319] = 0;
   out_1034673942754552680[320] = 0;
   out_1034673942754552680[321] = 0;
   out_1034673942754552680[322] = 0;
   out_1034673942754552680[323] = 1;
}
void h_4(double *state, double *unused, double *out_3839064210202428543) {
   out_3839064210202428543[0] = state[6] + state[9];
   out_3839064210202428543[1] = state[7] + state[10];
   out_3839064210202428543[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_6334055301590513462) {
   out_6334055301590513462[0] = 0;
   out_6334055301590513462[1] = 0;
   out_6334055301590513462[2] = 0;
   out_6334055301590513462[3] = 0;
   out_6334055301590513462[4] = 0;
   out_6334055301590513462[5] = 0;
   out_6334055301590513462[6] = 1;
   out_6334055301590513462[7] = 0;
   out_6334055301590513462[8] = 0;
   out_6334055301590513462[9] = 1;
   out_6334055301590513462[10] = 0;
   out_6334055301590513462[11] = 0;
   out_6334055301590513462[12] = 0;
   out_6334055301590513462[13] = 0;
   out_6334055301590513462[14] = 0;
   out_6334055301590513462[15] = 0;
   out_6334055301590513462[16] = 0;
   out_6334055301590513462[17] = 0;
   out_6334055301590513462[18] = 0;
   out_6334055301590513462[19] = 0;
   out_6334055301590513462[20] = 0;
   out_6334055301590513462[21] = 0;
   out_6334055301590513462[22] = 0;
   out_6334055301590513462[23] = 0;
   out_6334055301590513462[24] = 0;
   out_6334055301590513462[25] = 1;
   out_6334055301590513462[26] = 0;
   out_6334055301590513462[27] = 0;
   out_6334055301590513462[28] = 1;
   out_6334055301590513462[29] = 0;
   out_6334055301590513462[30] = 0;
   out_6334055301590513462[31] = 0;
   out_6334055301590513462[32] = 0;
   out_6334055301590513462[33] = 0;
   out_6334055301590513462[34] = 0;
   out_6334055301590513462[35] = 0;
   out_6334055301590513462[36] = 0;
   out_6334055301590513462[37] = 0;
   out_6334055301590513462[38] = 0;
   out_6334055301590513462[39] = 0;
   out_6334055301590513462[40] = 0;
   out_6334055301590513462[41] = 0;
   out_6334055301590513462[42] = 0;
   out_6334055301590513462[43] = 0;
   out_6334055301590513462[44] = 1;
   out_6334055301590513462[45] = 0;
   out_6334055301590513462[46] = 0;
   out_6334055301590513462[47] = 1;
   out_6334055301590513462[48] = 0;
   out_6334055301590513462[49] = 0;
   out_6334055301590513462[50] = 0;
   out_6334055301590513462[51] = 0;
   out_6334055301590513462[52] = 0;
   out_6334055301590513462[53] = 0;
}
void h_10(double *state, double *unused, double *out_5206229137225820555) {
   out_5206229137225820555[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_5206229137225820555[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_5206229137225820555[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_6771565151796704241) {
   out_6771565151796704241[0] = 0;
   out_6771565151796704241[1] = 9.8100000000000005*cos(state[1]);
   out_6771565151796704241[2] = 0;
   out_6771565151796704241[3] = 0;
   out_6771565151796704241[4] = -state[8];
   out_6771565151796704241[5] = state[7];
   out_6771565151796704241[6] = 0;
   out_6771565151796704241[7] = state[5];
   out_6771565151796704241[8] = -state[4];
   out_6771565151796704241[9] = 0;
   out_6771565151796704241[10] = 0;
   out_6771565151796704241[11] = 0;
   out_6771565151796704241[12] = 1;
   out_6771565151796704241[13] = 0;
   out_6771565151796704241[14] = 0;
   out_6771565151796704241[15] = 1;
   out_6771565151796704241[16] = 0;
   out_6771565151796704241[17] = 0;
   out_6771565151796704241[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_6771565151796704241[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_6771565151796704241[20] = 0;
   out_6771565151796704241[21] = state[8];
   out_6771565151796704241[22] = 0;
   out_6771565151796704241[23] = -state[6];
   out_6771565151796704241[24] = -state[5];
   out_6771565151796704241[25] = 0;
   out_6771565151796704241[26] = state[3];
   out_6771565151796704241[27] = 0;
   out_6771565151796704241[28] = 0;
   out_6771565151796704241[29] = 0;
   out_6771565151796704241[30] = 0;
   out_6771565151796704241[31] = 1;
   out_6771565151796704241[32] = 0;
   out_6771565151796704241[33] = 0;
   out_6771565151796704241[34] = 1;
   out_6771565151796704241[35] = 0;
   out_6771565151796704241[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_6771565151796704241[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_6771565151796704241[38] = 0;
   out_6771565151796704241[39] = -state[7];
   out_6771565151796704241[40] = state[6];
   out_6771565151796704241[41] = 0;
   out_6771565151796704241[42] = state[4];
   out_6771565151796704241[43] = -state[3];
   out_6771565151796704241[44] = 0;
   out_6771565151796704241[45] = 0;
   out_6771565151796704241[46] = 0;
   out_6771565151796704241[47] = 0;
   out_6771565151796704241[48] = 0;
   out_6771565151796704241[49] = 0;
   out_6771565151796704241[50] = 1;
   out_6771565151796704241[51] = 0;
   out_6771565151796704241[52] = 0;
   out_6771565151796704241[53] = 1;
}
void h_13(double *state, double *unused, double *out_782456130145640928) {
   out_782456130145640928[0] = state[3];
   out_782456130145640928[1] = state[4];
   out_782456130145640928[2] = state[5];
}
void H_13(double *state, double *unused, double *out_1276575906726187467) {
   out_1276575906726187467[0] = 0;
   out_1276575906726187467[1] = 0;
   out_1276575906726187467[2] = 0;
   out_1276575906726187467[3] = 1;
   out_1276575906726187467[4] = 0;
   out_1276575906726187467[5] = 0;
   out_1276575906726187467[6] = 0;
   out_1276575906726187467[7] = 0;
   out_1276575906726187467[8] = 0;
   out_1276575906726187467[9] = 0;
   out_1276575906726187467[10] = 0;
   out_1276575906726187467[11] = 0;
   out_1276575906726187467[12] = 0;
   out_1276575906726187467[13] = 0;
   out_1276575906726187467[14] = 0;
   out_1276575906726187467[15] = 0;
   out_1276575906726187467[16] = 0;
   out_1276575906726187467[17] = 0;
   out_1276575906726187467[18] = 0;
   out_1276575906726187467[19] = 0;
   out_1276575906726187467[20] = 0;
   out_1276575906726187467[21] = 0;
   out_1276575906726187467[22] = 1;
   out_1276575906726187467[23] = 0;
   out_1276575906726187467[24] = 0;
   out_1276575906726187467[25] = 0;
   out_1276575906726187467[26] = 0;
   out_1276575906726187467[27] = 0;
   out_1276575906726187467[28] = 0;
   out_1276575906726187467[29] = 0;
   out_1276575906726187467[30] = 0;
   out_1276575906726187467[31] = 0;
   out_1276575906726187467[32] = 0;
   out_1276575906726187467[33] = 0;
   out_1276575906726187467[34] = 0;
   out_1276575906726187467[35] = 0;
   out_1276575906726187467[36] = 0;
   out_1276575906726187467[37] = 0;
   out_1276575906726187467[38] = 0;
   out_1276575906726187467[39] = 0;
   out_1276575906726187467[40] = 0;
   out_1276575906726187467[41] = 1;
   out_1276575906726187467[42] = 0;
   out_1276575906726187467[43] = 0;
   out_1276575906726187467[44] = 0;
   out_1276575906726187467[45] = 0;
   out_1276575906726187467[46] = 0;
   out_1276575906726187467[47] = 0;
   out_1276575906726187467[48] = 0;
   out_1276575906726187467[49] = 0;
   out_1276575906726187467[50] = 0;
   out_1276575906726187467[51] = 0;
   out_1276575906726187467[52] = 0;
   out_1276575906726187467[53] = 0;
}
void h_14(double *state, double *unused, double *out_1414939179440920925) {
   out_1414939179440920925[0] = state[6];
   out_1414939179440920925[1] = state[7];
   out_1414939179440920925[2] = state[8];
}
void H_14(double *state, double *unused, double *out_2370814445251028933) {
   out_2370814445251028933[0] = 0;
   out_2370814445251028933[1] = 0;
   out_2370814445251028933[2] = 0;
   out_2370814445251028933[3] = 0;
   out_2370814445251028933[4] = 0;
   out_2370814445251028933[5] = 0;
   out_2370814445251028933[6] = 1;
   out_2370814445251028933[7] = 0;
   out_2370814445251028933[8] = 0;
   out_2370814445251028933[9] = 0;
   out_2370814445251028933[10] = 0;
   out_2370814445251028933[11] = 0;
   out_2370814445251028933[12] = 0;
   out_2370814445251028933[13] = 0;
   out_2370814445251028933[14] = 0;
   out_2370814445251028933[15] = 0;
   out_2370814445251028933[16] = 0;
   out_2370814445251028933[17] = 0;
   out_2370814445251028933[18] = 0;
   out_2370814445251028933[19] = 0;
   out_2370814445251028933[20] = 0;
   out_2370814445251028933[21] = 0;
   out_2370814445251028933[22] = 0;
   out_2370814445251028933[23] = 0;
   out_2370814445251028933[24] = 0;
   out_2370814445251028933[25] = 1;
   out_2370814445251028933[26] = 0;
   out_2370814445251028933[27] = 0;
   out_2370814445251028933[28] = 0;
   out_2370814445251028933[29] = 0;
   out_2370814445251028933[30] = 0;
   out_2370814445251028933[31] = 0;
   out_2370814445251028933[32] = 0;
   out_2370814445251028933[33] = 0;
   out_2370814445251028933[34] = 0;
   out_2370814445251028933[35] = 0;
   out_2370814445251028933[36] = 0;
   out_2370814445251028933[37] = 0;
   out_2370814445251028933[38] = 0;
   out_2370814445251028933[39] = 0;
   out_2370814445251028933[40] = 0;
   out_2370814445251028933[41] = 0;
   out_2370814445251028933[42] = 0;
   out_2370814445251028933[43] = 0;
   out_2370814445251028933[44] = 1;
   out_2370814445251028933[45] = 0;
   out_2370814445251028933[46] = 0;
   out_2370814445251028933[47] = 0;
   out_2370814445251028933[48] = 0;
   out_2370814445251028933[49] = 0;
   out_2370814445251028933[50] = 0;
   out_2370814445251028933[51] = 0;
   out_2370814445251028933[52] = 0;
   out_2370814445251028933[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_705359616218612747) {
  err_fun(nom_x, delta_x, out_705359616218612747);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5760620970478963215) {
  inv_err_fun(nom_x, true_x, out_5760620970478963215);
}
void pose_H_mod_fun(double *state, double *out_42187015010369244) {
  H_mod_fun(state, out_42187015010369244);
}
void pose_f_fun(double *state, double dt, double *out_8343667058164137028) {
  f_fun(state,  dt, out_8343667058164137028);
}
void pose_F_fun(double *state, double dt, double *out_1034673942754552680) {
  F_fun(state,  dt, out_1034673942754552680);
}
void pose_h_4(double *state, double *unused, double *out_3839064210202428543) {
  h_4(state, unused, out_3839064210202428543);
}
void pose_H_4(double *state, double *unused, double *out_6334055301590513462) {
  H_4(state, unused, out_6334055301590513462);
}
void pose_h_10(double *state, double *unused, double *out_5206229137225820555) {
  h_10(state, unused, out_5206229137225820555);
}
void pose_H_10(double *state, double *unused, double *out_6771565151796704241) {
  H_10(state, unused, out_6771565151796704241);
}
void pose_h_13(double *state, double *unused, double *out_782456130145640928) {
  h_13(state, unused, out_782456130145640928);
}
void pose_H_13(double *state, double *unused, double *out_1276575906726187467) {
  H_13(state, unused, out_1276575906726187467);
}
void pose_h_14(double *state, double *unused, double *out_1414939179440920925) {
  h_14(state, unused, out_1414939179440920925);
}
void pose_H_14(double *state, double *unused, double *out_2370814445251028933) {
  H_14(state, unused, out_2370814445251028933);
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
