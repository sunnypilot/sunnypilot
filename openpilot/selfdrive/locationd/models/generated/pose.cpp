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
void err_fun(double *nom_x, double *delta_x, double *out_7394057566307680904) {
   out_7394057566307680904[0] = delta_x[0] + nom_x[0];
   out_7394057566307680904[1] = delta_x[1] + nom_x[1];
   out_7394057566307680904[2] = delta_x[2] + nom_x[2];
   out_7394057566307680904[3] = delta_x[3] + nom_x[3];
   out_7394057566307680904[4] = delta_x[4] + nom_x[4];
   out_7394057566307680904[5] = delta_x[5] + nom_x[5];
   out_7394057566307680904[6] = delta_x[6] + nom_x[6];
   out_7394057566307680904[7] = delta_x[7] + nom_x[7];
   out_7394057566307680904[8] = delta_x[8] + nom_x[8];
   out_7394057566307680904[9] = delta_x[9] + nom_x[9];
   out_7394057566307680904[10] = delta_x[10] + nom_x[10];
   out_7394057566307680904[11] = delta_x[11] + nom_x[11];
   out_7394057566307680904[12] = delta_x[12] + nom_x[12];
   out_7394057566307680904[13] = delta_x[13] + nom_x[13];
   out_7394057566307680904[14] = delta_x[14] + nom_x[14];
   out_7394057566307680904[15] = delta_x[15] + nom_x[15];
   out_7394057566307680904[16] = delta_x[16] + nom_x[16];
   out_7394057566307680904[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_1250221519122191413) {
   out_1250221519122191413[0] = -nom_x[0] + true_x[0];
   out_1250221519122191413[1] = -nom_x[1] + true_x[1];
   out_1250221519122191413[2] = -nom_x[2] + true_x[2];
   out_1250221519122191413[3] = -nom_x[3] + true_x[3];
   out_1250221519122191413[4] = -nom_x[4] + true_x[4];
   out_1250221519122191413[5] = -nom_x[5] + true_x[5];
   out_1250221519122191413[6] = -nom_x[6] + true_x[6];
   out_1250221519122191413[7] = -nom_x[7] + true_x[7];
   out_1250221519122191413[8] = -nom_x[8] + true_x[8];
   out_1250221519122191413[9] = -nom_x[9] + true_x[9];
   out_1250221519122191413[10] = -nom_x[10] + true_x[10];
   out_1250221519122191413[11] = -nom_x[11] + true_x[11];
   out_1250221519122191413[12] = -nom_x[12] + true_x[12];
   out_1250221519122191413[13] = -nom_x[13] + true_x[13];
   out_1250221519122191413[14] = -nom_x[14] + true_x[14];
   out_1250221519122191413[15] = -nom_x[15] + true_x[15];
   out_1250221519122191413[16] = -nom_x[16] + true_x[16];
   out_1250221519122191413[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_1893975701834520563) {
   out_1893975701834520563[0] = 1.0;
   out_1893975701834520563[1] = 0.0;
   out_1893975701834520563[2] = 0.0;
   out_1893975701834520563[3] = 0.0;
   out_1893975701834520563[4] = 0.0;
   out_1893975701834520563[5] = 0.0;
   out_1893975701834520563[6] = 0.0;
   out_1893975701834520563[7] = 0.0;
   out_1893975701834520563[8] = 0.0;
   out_1893975701834520563[9] = 0.0;
   out_1893975701834520563[10] = 0.0;
   out_1893975701834520563[11] = 0.0;
   out_1893975701834520563[12] = 0.0;
   out_1893975701834520563[13] = 0.0;
   out_1893975701834520563[14] = 0.0;
   out_1893975701834520563[15] = 0.0;
   out_1893975701834520563[16] = 0.0;
   out_1893975701834520563[17] = 0.0;
   out_1893975701834520563[18] = 0.0;
   out_1893975701834520563[19] = 1.0;
   out_1893975701834520563[20] = 0.0;
   out_1893975701834520563[21] = 0.0;
   out_1893975701834520563[22] = 0.0;
   out_1893975701834520563[23] = 0.0;
   out_1893975701834520563[24] = 0.0;
   out_1893975701834520563[25] = 0.0;
   out_1893975701834520563[26] = 0.0;
   out_1893975701834520563[27] = 0.0;
   out_1893975701834520563[28] = 0.0;
   out_1893975701834520563[29] = 0.0;
   out_1893975701834520563[30] = 0.0;
   out_1893975701834520563[31] = 0.0;
   out_1893975701834520563[32] = 0.0;
   out_1893975701834520563[33] = 0.0;
   out_1893975701834520563[34] = 0.0;
   out_1893975701834520563[35] = 0.0;
   out_1893975701834520563[36] = 0.0;
   out_1893975701834520563[37] = 0.0;
   out_1893975701834520563[38] = 1.0;
   out_1893975701834520563[39] = 0.0;
   out_1893975701834520563[40] = 0.0;
   out_1893975701834520563[41] = 0.0;
   out_1893975701834520563[42] = 0.0;
   out_1893975701834520563[43] = 0.0;
   out_1893975701834520563[44] = 0.0;
   out_1893975701834520563[45] = 0.0;
   out_1893975701834520563[46] = 0.0;
   out_1893975701834520563[47] = 0.0;
   out_1893975701834520563[48] = 0.0;
   out_1893975701834520563[49] = 0.0;
   out_1893975701834520563[50] = 0.0;
   out_1893975701834520563[51] = 0.0;
   out_1893975701834520563[52] = 0.0;
   out_1893975701834520563[53] = 0.0;
   out_1893975701834520563[54] = 0.0;
   out_1893975701834520563[55] = 0.0;
   out_1893975701834520563[56] = 0.0;
   out_1893975701834520563[57] = 1.0;
   out_1893975701834520563[58] = 0.0;
   out_1893975701834520563[59] = 0.0;
   out_1893975701834520563[60] = 0.0;
   out_1893975701834520563[61] = 0.0;
   out_1893975701834520563[62] = 0.0;
   out_1893975701834520563[63] = 0.0;
   out_1893975701834520563[64] = 0.0;
   out_1893975701834520563[65] = 0.0;
   out_1893975701834520563[66] = 0.0;
   out_1893975701834520563[67] = 0.0;
   out_1893975701834520563[68] = 0.0;
   out_1893975701834520563[69] = 0.0;
   out_1893975701834520563[70] = 0.0;
   out_1893975701834520563[71] = 0.0;
   out_1893975701834520563[72] = 0.0;
   out_1893975701834520563[73] = 0.0;
   out_1893975701834520563[74] = 0.0;
   out_1893975701834520563[75] = 0.0;
   out_1893975701834520563[76] = 1.0;
   out_1893975701834520563[77] = 0.0;
   out_1893975701834520563[78] = 0.0;
   out_1893975701834520563[79] = 0.0;
   out_1893975701834520563[80] = 0.0;
   out_1893975701834520563[81] = 0.0;
   out_1893975701834520563[82] = 0.0;
   out_1893975701834520563[83] = 0.0;
   out_1893975701834520563[84] = 0.0;
   out_1893975701834520563[85] = 0.0;
   out_1893975701834520563[86] = 0.0;
   out_1893975701834520563[87] = 0.0;
   out_1893975701834520563[88] = 0.0;
   out_1893975701834520563[89] = 0.0;
   out_1893975701834520563[90] = 0.0;
   out_1893975701834520563[91] = 0.0;
   out_1893975701834520563[92] = 0.0;
   out_1893975701834520563[93] = 0.0;
   out_1893975701834520563[94] = 0.0;
   out_1893975701834520563[95] = 1.0;
   out_1893975701834520563[96] = 0.0;
   out_1893975701834520563[97] = 0.0;
   out_1893975701834520563[98] = 0.0;
   out_1893975701834520563[99] = 0.0;
   out_1893975701834520563[100] = 0.0;
   out_1893975701834520563[101] = 0.0;
   out_1893975701834520563[102] = 0.0;
   out_1893975701834520563[103] = 0.0;
   out_1893975701834520563[104] = 0.0;
   out_1893975701834520563[105] = 0.0;
   out_1893975701834520563[106] = 0.0;
   out_1893975701834520563[107] = 0.0;
   out_1893975701834520563[108] = 0.0;
   out_1893975701834520563[109] = 0.0;
   out_1893975701834520563[110] = 0.0;
   out_1893975701834520563[111] = 0.0;
   out_1893975701834520563[112] = 0.0;
   out_1893975701834520563[113] = 0.0;
   out_1893975701834520563[114] = 1.0;
   out_1893975701834520563[115] = 0.0;
   out_1893975701834520563[116] = 0.0;
   out_1893975701834520563[117] = 0.0;
   out_1893975701834520563[118] = 0.0;
   out_1893975701834520563[119] = 0.0;
   out_1893975701834520563[120] = 0.0;
   out_1893975701834520563[121] = 0.0;
   out_1893975701834520563[122] = 0.0;
   out_1893975701834520563[123] = 0.0;
   out_1893975701834520563[124] = 0.0;
   out_1893975701834520563[125] = 0.0;
   out_1893975701834520563[126] = 0.0;
   out_1893975701834520563[127] = 0.0;
   out_1893975701834520563[128] = 0.0;
   out_1893975701834520563[129] = 0.0;
   out_1893975701834520563[130] = 0.0;
   out_1893975701834520563[131] = 0.0;
   out_1893975701834520563[132] = 0.0;
   out_1893975701834520563[133] = 1.0;
   out_1893975701834520563[134] = 0.0;
   out_1893975701834520563[135] = 0.0;
   out_1893975701834520563[136] = 0.0;
   out_1893975701834520563[137] = 0.0;
   out_1893975701834520563[138] = 0.0;
   out_1893975701834520563[139] = 0.0;
   out_1893975701834520563[140] = 0.0;
   out_1893975701834520563[141] = 0.0;
   out_1893975701834520563[142] = 0.0;
   out_1893975701834520563[143] = 0.0;
   out_1893975701834520563[144] = 0.0;
   out_1893975701834520563[145] = 0.0;
   out_1893975701834520563[146] = 0.0;
   out_1893975701834520563[147] = 0.0;
   out_1893975701834520563[148] = 0.0;
   out_1893975701834520563[149] = 0.0;
   out_1893975701834520563[150] = 0.0;
   out_1893975701834520563[151] = 0.0;
   out_1893975701834520563[152] = 1.0;
   out_1893975701834520563[153] = 0.0;
   out_1893975701834520563[154] = 0.0;
   out_1893975701834520563[155] = 0.0;
   out_1893975701834520563[156] = 0.0;
   out_1893975701834520563[157] = 0.0;
   out_1893975701834520563[158] = 0.0;
   out_1893975701834520563[159] = 0.0;
   out_1893975701834520563[160] = 0.0;
   out_1893975701834520563[161] = 0.0;
   out_1893975701834520563[162] = 0.0;
   out_1893975701834520563[163] = 0.0;
   out_1893975701834520563[164] = 0.0;
   out_1893975701834520563[165] = 0.0;
   out_1893975701834520563[166] = 0.0;
   out_1893975701834520563[167] = 0.0;
   out_1893975701834520563[168] = 0.0;
   out_1893975701834520563[169] = 0.0;
   out_1893975701834520563[170] = 0.0;
   out_1893975701834520563[171] = 1.0;
   out_1893975701834520563[172] = 0.0;
   out_1893975701834520563[173] = 0.0;
   out_1893975701834520563[174] = 0.0;
   out_1893975701834520563[175] = 0.0;
   out_1893975701834520563[176] = 0.0;
   out_1893975701834520563[177] = 0.0;
   out_1893975701834520563[178] = 0.0;
   out_1893975701834520563[179] = 0.0;
   out_1893975701834520563[180] = 0.0;
   out_1893975701834520563[181] = 0.0;
   out_1893975701834520563[182] = 0.0;
   out_1893975701834520563[183] = 0.0;
   out_1893975701834520563[184] = 0.0;
   out_1893975701834520563[185] = 0.0;
   out_1893975701834520563[186] = 0.0;
   out_1893975701834520563[187] = 0.0;
   out_1893975701834520563[188] = 0.0;
   out_1893975701834520563[189] = 0.0;
   out_1893975701834520563[190] = 1.0;
   out_1893975701834520563[191] = 0.0;
   out_1893975701834520563[192] = 0.0;
   out_1893975701834520563[193] = 0.0;
   out_1893975701834520563[194] = 0.0;
   out_1893975701834520563[195] = 0.0;
   out_1893975701834520563[196] = 0.0;
   out_1893975701834520563[197] = 0.0;
   out_1893975701834520563[198] = 0.0;
   out_1893975701834520563[199] = 0.0;
   out_1893975701834520563[200] = 0.0;
   out_1893975701834520563[201] = 0.0;
   out_1893975701834520563[202] = 0.0;
   out_1893975701834520563[203] = 0.0;
   out_1893975701834520563[204] = 0.0;
   out_1893975701834520563[205] = 0.0;
   out_1893975701834520563[206] = 0.0;
   out_1893975701834520563[207] = 0.0;
   out_1893975701834520563[208] = 0.0;
   out_1893975701834520563[209] = 1.0;
   out_1893975701834520563[210] = 0.0;
   out_1893975701834520563[211] = 0.0;
   out_1893975701834520563[212] = 0.0;
   out_1893975701834520563[213] = 0.0;
   out_1893975701834520563[214] = 0.0;
   out_1893975701834520563[215] = 0.0;
   out_1893975701834520563[216] = 0.0;
   out_1893975701834520563[217] = 0.0;
   out_1893975701834520563[218] = 0.0;
   out_1893975701834520563[219] = 0.0;
   out_1893975701834520563[220] = 0.0;
   out_1893975701834520563[221] = 0.0;
   out_1893975701834520563[222] = 0.0;
   out_1893975701834520563[223] = 0.0;
   out_1893975701834520563[224] = 0.0;
   out_1893975701834520563[225] = 0.0;
   out_1893975701834520563[226] = 0.0;
   out_1893975701834520563[227] = 0.0;
   out_1893975701834520563[228] = 1.0;
   out_1893975701834520563[229] = 0.0;
   out_1893975701834520563[230] = 0.0;
   out_1893975701834520563[231] = 0.0;
   out_1893975701834520563[232] = 0.0;
   out_1893975701834520563[233] = 0.0;
   out_1893975701834520563[234] = 0.0;
   out_1893975701834520563[235] = 0.0;
   out_1893975701834520563[236] = 0.0;
   out_1893975701834520563[237] = 0.0;
   out_1893975701834520563[238] = 0.0;
   out_1893975701834520563[239] = 0.0;
   out_1893975701834520563[240] = 0.0;
   out_1893975701834520563[241] = 0.0;
   out_1893975701834520563[242] = 0.0;
   out_1893975701834520563[243] = 0.0;
   out_1893975701834520563[244] = 0.0;
   out_1893975701834520563[245] = 0.0;
   out_1893975701834520563[246] = 0.0;
   out_1893975701834520563[247] = 1.0;
   out_1893975701834520563[248] = 0.0;
   out_1893975701834520563[249] = 0.0;
   out_1893975701834520563[250] = 0.0;
   out_1893975701834520563[251] = 0.0;
   out_1893975701834520563[252] = 0.0;
   out_1893975701834520563[253] = 0.0;
   out_1893975701834520563[254] = 0.0;
   out_1893975701834520563[255] = 0.0;
   out_1893975701834520563[256] = 0.0;
   out_1893975701834520563[257] = 0.0;
   out_1893975701834520563[258] = 0.0;
   out_1893975701834520563[259] = 0.0;
   out_1893975701834520563[260] = 0.0;
   out_1893975701834520563[261] = 0.0;
   out_1893975701834520563[262] = 0.0;
   out_1893975701834520563[263] = 0.0;
   out_1893975701834520563[264] = 0.0;
   out_1893975701834520563[265] = 0.0;
   out_1893975701834520563[266] = 1.0;
   out_1893975701834520563[267] = 0.0;
   out_1893975701834520563[268] = 0.0;
   out_1893975701834520563[269] = 0.0;
   out_1893975701834520563[270] = 0.0;
   out_1893975701834520563[271] = 0.0;
   out_1893975701834520563[272] = 0.0;
   out_1893975701834520563[273] = 0.0;
   out_1893975701834520563[274] = 0.0;
   out_1893975701834520563[275] = 0.0;
   out_1893975701834520563[276] = 0.0;
   out_1893975701834520563[277] = 0.0;
   out_1893975701834520563[278] = 0.0;
   out_1893975701834520563[279] = 0.0;
   out_1893975701834520563[280] = 0.0;
   out_1893975701834520563[281] = 0.0;
   out_1893975701834520563[282] = 0.0;
   out_1893975701834520563[283] = 0.0;
   out_1893975701834520563[284] = 0.0;
   out_1893975701834520563[285] = 1.0;
   out_1893975701834520563[286] = 0.0;
   out_1893975701834520563[287] = 0.0;
   out_1893975701834520563[288] = 0.0;
   out_1893975701834520563[289] = 0.0;
   out_1893975701834520563[290] = 0.0;
   out_1893975701834520563[291] = 0.0;
   out_1893975701834520563[292] = 0.0;
   out_1893975701834520563[293] = 0.0;
   out_1893975701834520563[294] = 0.0;
   out_1893975701834520563[295] = 0.0;
   out_1893975701834520563[296] = 0.0;
   out_1893975701834520563[297] = 0.0;
   out_1893975701834520563[298] = 0.0;
   out_1893975701834520563[299] = 0.0;
   out_1893975701834520563[300] = 0.0;
   out_1893975701834520563[301] = 0.0;
   out_1893975701834520563[302] = 0.0;
   out_1893975701834520563[303] = 0.0;
   out_1893975701834520563[304] = 1.0;
   out_1893975701834520563[305] = 0.0;
   out_1893975701834520563[306] = 0.0;
   out_1893975701834520563[307] = 0.0;
   out_1893975701834520563[308] = 0.0;
   out_1893975701834520563[309] = 0.0;
   out_1893975701834520563[310] = 0.0;
   out_1893975701834520563[311] = 0.0;
   out_1893975701834520563[312] = 0.0;
   out_1893975701834520563[313] = 0.0;
   out_1893975701834520563[314] = 0.0;
   out_1893975701834520563[315] = 0.0;
   out_1893975701834520563[316] = 0.0;
   out_1893975701834520563[317] = 0.0;
   out_1893975701834520563[318] = 0.0;
   out_1893975701834520563[319] = 0.0;
   out_1893975701834520563[320] = 0.0;
   out_1893975701834520563[321] = 0.0;
   out_1893975701834520563[322] = 0.0;
   out_1893975701834520563[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_891829569218287063) {
   out_891829569218287063[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_891829569218287063[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_891829569218287063[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_891829569218287063[3] = dt*state[12] + state[3];
   out_891829569218287063[4] = dt*state[13] + state[4];
   out_891829569218287063[5] = dt*state[14] + state[5];
   out_891829569218287063[6] = state[6];
   out_891829569218287063[7] = state[7];
   out_891829569218287063[8] = state[8];
   out_891829569218287063[9] = state[9];
   out_891829569218287063[10] = state[10];
   out_891829569218287063[11] = state[11];
   out_891829569218287063[12] = state[12];
   out_891829569218287063[13] = state[13];
   out_891829569218287063[14] = state[14];
   out_891829569218287063[15] = state[15];
   out_891829569218287063[16] = state[16];
   out_891829569218287063[17] = state[17];
}
void F_fun(double *state, double dt, double *out_5620913704230134522) {
   out_5620913704230134522[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5620913704230134522[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5620913704230134522[2] = 0;
   out_5620913704230134522[3] = 0;
   out_5620913704230134522[4] = 0;
   out_5620913704230134522[5] = 0;
   out_5620913704230134522[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5620913704230134522[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5620913704230134522[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5620913704230134522[9] = 0;
   out_5620913704230134522[10] = 0;
   out_5620913704230134522[11] = 0;
   out_5620913704230134522[12] = 0;
   out_5620913704230134522[13] = 0;
   out_5620913704230134522[14] = 0;
   out_5620913704230134522[15] = 0;
   out_5620913704230134522[16] = 0;
   out_5620913704230134522[17] = 0;
   out_5620913704230134522[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5620913704230134522[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5620913704230134522[20] = 0;
   out_5620913704230134522[21] = 0;
   out_5620913704230134522[22] = 0;
   out_5620913704230134522[23] = 0;
   out_5620913704230134522[24] = 0;
   out_5620913704230134522[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5620913704230134522[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5620913704230134522[27] = 0;
   out_5620913704230134522[28] = 0;
   out_5620913704230134522[29] = 0;
   out_5620913704230134522[30] = 0;
   out_5620913704230134522[31] = 0;
   out_5620913704230134522[32] = 0;
   out_5620913704230134522[33] = 0;
   out_5620913704230134522[34] = 0;
   out_5620913704230134522[35] = 0;
   out_5620913704230134522[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5620913704230134522[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5620913704230134522[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5620913704230134522[39] = 0;
   out_5620913704230134522[40] = 0;
   out_5620913704230134522[41] = 0;
   out_5620913704230134522[42] = 0;
   out_5620913704230134522[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5620913704230134522[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5620913704230134522[45] = 0;
   out_5620913704230134522[46] = 0;
   out_5620913704230134522[47] = 0;
   out_5620913704230134522[48] = 0;
   out_5620913704230134522[49] = 0;
   out_5620913704230134522[50] = 0;
   out_5620913704230134522[51] = 0;
   out_5620913704230134522[52] = 0;
   out_5620913704230134522[53] = 0;
   out_5620913704230134522[54] = 0;
   out_5620913704230134522[55] = 0;
   out_5620913704230134522[56] = 0;
   out_5620913704230134522[57] = 1;
   out_5620913704230134522[58] = 0;
   out_5620913704230134522[59] = 0;
   out_5620913704230134522[60] = 0;
   out_5620913704230134522[61] = 0;
   out_5620913704230134522[62] = 0;
   out_5620913704230134522[63] = 0;
   out_5620913704230134522[64] = 0;
   out_5620913704230134522[65] = 0;
   out_5620913704230134522[66] = dt;
   out_5620913704230134522[67] = 0;
   out_5620913704230134522[68] = 0;
   out_5620913704230134522[69] = 0;
   out_5620913704230134522[70] = 0;
   out_5620913704230134522[71] = 0;
   out_5620913704230134522[72] = 0;
   out_5620913704230134522[73] = 0;
   out_5620913704230134522[74] = 0;
   out_5620913704230134522[75] = 0;
   out_5620913704230134522[76] = 1;
   out_5620913704230134522[77] = 0;
   out_5620913704230134522[78] = 0;
   out_5620913704230134522[79] = 0;
   out_5620913704230134522[80] = 0;
   out_5620913704230134522[81] = 0;
   out_5620913704230134522[82] = 0;
   out_5620913704230134522[83] = 0;
   out_5620913704230134522[84] = 0;
   out_5620913704230134522[85] = dt;
   out_5620913704230134522[86] = 0;
   out_5620913704230134522[87] = 0;
   out_5620913704230134522[88] = 0;
   out_5620913704230134522[89] = 0;
   out_5620913704230134522[90] = 0;
   out_5620913704230134522[91] = 0;
   out_5620913704230134522[92] = 0;
   out_5620913704230134522[93] = 0;
   out_5620913704230134522[94] = 0;
   out_5620913704230134522[95] = 1;
   out_5620913704230134522[96] = 0;
   out_5620913704230134522[97] = 0;
   out_5620913704230134522[98] = 0;
   out_5620913704230134522[99] = 0;
   out_5620913704230134522[100] = 0;
   out_5620913704230134522[101] = 0;
   out_5620913704230134522[102] = 0;
   out_5620913704230134522[103] = 0;
   out_5620913704230134522[104] = dt;
   out_5620913704230134522[105] = 0;
   out_5620913704230134522[106] = 0;
   out_5620913704230134522[107] = 0;
   out_5620913704230134522[108] = 0;
   out_5620913704230134522[109] = 0;
   out_5620913704230134522[110] = 0;
   out_5620913704230134522[111] = 0;
   out_5620913704230134522[112] = 0;
   out_5620913704230134522[113] = 0;
   out_5620913704230134522[114] = 1;
   out_5620913704230134522[115] = 0;
   out_5620913704230134522[116] = 0;
   out_5620913704230134522[117] = 0;
   out_5620913704230134522[118] = 0;
   out_5620913704230134522[119] = 0;
   out_5620913704230134522[120] = 0;
   out_5620913704230134522[121] = 0;
   out_5620913704230134522[122] = 0;
   out_5620913704230134522[123] = 0;
   out_5620913704230134522[124] = 0;
   out_5620913704230134522[125] = 0;
   out_5620913704230134522[126] = 0;
   out_5620913704230134522[127] = 0;
   out_5620913704230134522[128] = 0;
   out_5620913704230134522[129] = 0;
   out_5620913704230134522[130] = 0;
   out_5620913704230134522[131] = 0;
   out_5620913704230134522[132] = 0;
   out_5620913704230134522[133] = 1;
   out_5620913704230134522[134] = 0;
   out_5620913704230134522[135] = 0;
   out_5620913704230134522[136] = 0;
   out_5620913704230134522[137] = 0;
   out_5620913704230134522[138] = 0;
   out_5620913704230134522[139] = 0;
   out_5620913704230134522[140] = 0;
   out_5620913704230134522[141] = 0;
   out_5620913704230134522[142] = 0;
   out_5620913704230134522[143] = 0;
   out_5620913704230134522[144] = 0;
   out_5620913704230134522[145] = 0;
   out_5620913704230134522[146] = 0;
   out_5620913704230134522[147] = 0;
   out_5620913704230134522[148] = 0;
   out_5620913704230134522[149] = 0;
   out_5620913704230134522[150] = 0;
   out_5620913704230134522[151] = 0;
   out_5620913704230134522[152] = 1;
   out_5620913704230134522[153] = 0;
   out_5620913704230134522[154] = 0;
   out_5620913704230134522[155] = 0;
   out_5620913704230134522[156] = 0;
   out_5620913704230134522[157] = 0;
   out_5620913704230134522[158] = 0;
   out_5620913704230134522[159] = 0;
   out_5620913704230134522[160] = 0;
   out_5620913704230134522[161] = 0;
   out_5620913704230134522[162] = 0;
   out_5620913704230134522[163] = 0;
   out_5620913704230134522[164] = 0;
   out_5620913704230134522[165] = 0;
   out_5620913704230134522[166] = 0;
   out_5620913704230134522[167] = 0;
   out_5620913704230134522[168] = 0;
   out_5620913704230134522[169] = 0;
   out_5620913704230134522[170] = 0;
   out_5620913704230134522[171] = 1;
   out_5620913704230134522[172] = 0;
   out_5620913704230134522[173] = 0;
   out_5620913704230134522[174] = 0;
   out_5620913704230134522[175] = 0;
   out_5620913704230134522[176] = 0;
   out_5620913704230134522[177] = 0;
   out_5620913704230134522[178] = 0;
   out_5620913704230134522[179] = 0;
   out_5620913704230134522[180] = 0;
   out_5620913704230134522[181] = 0;
   out_5620913704230134522[182] = 0;
   out_5620913704230134522[183] = 0;
   out_5620913704230134522[184] = 0;
   out_5620913704230134522[185] = 0;
   out_5620913704230134522[186] = 0;
   out_5620913704230134522[187] = 0;
   out_5620913704230134522[188] = 0;
   out_5620913704230134522[189] = 0;
   out_5620913704230134522[190] = 1;
   out_5620913704230134522[191] = 0;
   out_5620913704230134522[192] = 0;
   out_5620913704230134522[193] = 0;
   out_5620913704230134522[194] = 0;
   out_5620913704230134522[195] = 0;
   out_5620913704230134522[196] = 0;
   out_5620913704230134522[197] = 0;
   out_5620913704230134522[198] = 0;
   out_5620913704230134522[199] = 0;
   out_5620913704230134522[200] = 0;
   out_5620913704230134522[201] = 0;
   out_5620913704230134522[202] = 0;
   out_5620913704230134522[203] = 0;
   out_5620913704230134522[204] = 0;
   out_5620913704230134522[205] = 0;
   out_5620913704230134522[206] = 0;
   out_5620913704230134522[207] = 0;
   out_5620913704230134522[208] = 0;
   out_5620913704230134522[209] = 1;
   out_5620913704230134522[210] = 0;
   out_5620913704230134522[211] = 0;
   out_5620913704230134522[212] = 0;
   out_5620913704230134522[213] = 0;
   out_5620913704230134522[214] = 0;
   out_5620913704230134522[215] = 0;
   out_5620913704230134522[216] = 0;
   out_5620913704230134522[217] = 0;
   out_5620913704230134522[218] = 0;
   out_5620913704230134522[219] = 0;
   out_5620913704230134522[220] = 0;
   out_5620913704230134522[221] = 0;
   out_5620913704230134522[222] = 0;
   out_5620913704230134522[223] = 0;
   out_5620913704230134522[224] = 0;
   out_5620913704230134522[225] = 0;
   out_5620913704230134522[226] = 0;
   out_5620913704230134522[227] = 0;
   out_5620913704230134522[228] = 1;
   out_5620913704230134522[229] = 0;
   out_5620913704230134522[230] = 0;
   out_5620913704230134522[231] = 0;
   out_5620913704230134522[232] = 0;
   out_5620913704230134522[233] = 0;
   out_5620913704230134522[234] = 0;
   out_5620913704230134522[235] = 0;
   out_5620913704230134522[236] = 0;
   out_5620913704230134522[237] = 0;
   out_5620913704230134522[238] = 0;
   out_5620913704230134522[239] = 0;
   out_5620913704230134522[240] = 0;
   out_5620913704230134522[241] = 0;
   out_5620913704230134522[242] = 0;
   out_5620913704230134522[243] = 0;
   out_5620913704230134522[244] = 0;
   out_5620913704230134522[245] = 0;
   out_5620913704230134522[246] = 0;
   out_5620913704230134522[247] = 1;
   out_5620913704230134522[248] = 0;
   out_5620913704230134522[249] = 0;
   out_5620913704230134522[250] = 0;
   out_5620913704230134522[251] = 0;
   out_5620913704230134522[252] = 0;
   out_5620913704230134522[253] = 0;
   out_5620913704230134522[254] = 0;
   out_5620913704230134522[255] = 0;
   out_5620913704230134522[256] = 0;
   out_5620913704230134522[257] = 0;
   out_5620913704230134522[258] = 0;
   out_5620913704230134522[259] = 0;
   out_5620913704230134522[260] = 0;
   out_5620913704230134522[261] = 0;
   out_5620913704230134522[262] = 0;
   out_5620913704230134522[263] = 0;
   out_5620913704230134522[264] = 0;
   out_5620913704230134522[265] = 0;
   out_5620913704230134522[266] = 1;
   out_5620913704230134522[267] = 0;
   out_5620913704230134522[268] = 0;
   out_5620913704230134522[269] = 0;
   out_5620913704230134522[270] = 0;
   out_5620913704230134522[271] = 0;
   out_5620913704230134522[272] = 0;
   out_5620913704230134522[273] = 0;
   out_5620913704230134522[274] = 0;
   out_5620913704230134522[275] = 0;
   out_5620913704230134522[276] = 0;
   out_5620913704230134522[277] = 0;
   out_5620913704230134522[278] = 0;
   out_5620913704230134522[279] = 0;
   out_5620913704230134522[280] = 0;
   out_5620913704230134522[281] = 0;
   out_5620913704230134522[282] = 0;
   out_5620913704230134522[283] = 0;
   out_5620913704230134522[284] = 0;
   out_5620913704230134522[285] = 1;
   out_5620913704230134522[286] = 0;
   out_5620913704230134522[287] = 0;
   out_5620913704230134522[288] = 0;
   out_5620913704230134522[289] = 0;
   out_5620913704230134522[290] = 0;
   out_5620913704230134522[291] = 0;
   out_5620913704230134522[292] = 0;
   out_5620913704230134522[293] = 0;
   out_5620913704230134522[294] = 0;
   out_5620913704230134522[295] = 0;
   out_5620913704230134522[296] = 0;
   out_5620913704230134522[297] = 0;
   out_5620913704230134522[298] = 0;
   out_5620913704230134522[299] = 0;
   out_5620913704230134522[300] = 0;
   out_5620913704230134522[301] = 0;
   out_5620913704230134522[302] = 0;
   out_5620913704230134522[303] = 0;
   out_5620913704230134522[304] = 1;
   out_5620913704230134522[305] = 0;
   out_5620913704230134522[306] = 0;
   out_5620913704230134522[307] = 0;
   out_5620913704230134522[308] = 0;
   out_5620913704230134522[309] = 0;
   out_5620913704230134522[310] = 0;
   out_5620913704230134522[311] = 0;
   out_5620913704230134522[312] = 0;
   out_5620913704230134522[313] = 0;
   out_5620913704230134522[314] = 0;
   out_5620913704230134522[315] = 0;
   out_5620913704230134522[316] = 0;
   out_5620913704230134522[317] = 0;
   out_5620913704230134522[318] = 0;
   out_5620913704230134522[319] = 0;
   out_5620913704230134522[320] = 0;
   out_5620913704230134522[321] = 0;
   out_5620913704230134522[322] = 0;
   out_5620913704230134522[323] = 1;
}
void h_4(double *state, double *unused, double *out_3600328339184617472) {
   out_3600328339184617472[0] = state[6] + state[9];
   out_3600328339184617472[1] = state[7] + state[10];
   out_3600328339184617472[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_7050385964223300779) {
   out_7050385964223300779[0] = 0;
   out_7050385964223300779[1] = 0;
   out_7050385964223300779[2] = 0;
   out_7050385964223300779[3] = 0;
   out_7050385964223300779[4] = 0;
   out_7050385964223300779[5] = 0;
   out_7050385964223300779[6] = 1;
   out_7050385964223300779[7] = 0;
   out_7050385964223300779[8] = 0;
   out_7050385964223300779[9] = 1;
   out_7050385964223300779[10] = 0;
   out_7050385964223300779[11] = 0;
   out_7050385964223300779[12] = 0;
   out_7050385964223300779[13] = 0;
   out_7050385964223300779[14] = 0;
   out_7050385964223300779[15] = 0;
   out_7050385964223300779[16] = 0;
   out_7050385964223300779[17] = 0;
   out_7050385964223300779[18] = 0;
   out_7050385964223300779[19] = 0;
   out_7050385964223300779[20] = 0;
   out_7050385964223300779[21] = 0;
   out_7050385964223300779[22] = 0;
   out_7050385964223300779[23] = 0;
   out_7050385964223300779[24] = 0;
   out_7050385964223300779[25] = 1;
   out_7050385964223300779[26] = 0;
   out_7050385964223300779[27] = 0;
   out_7050385964223300779[28] = 1;
   out_7050385964223300779[29] = 0;
   out_7050385964223300779[30] = 0;
   out_7050385964223300779[31] = 0;
   out_7050385964223300779[32] = 0;
   out_7050385964223300779[33] = 0;
   out_7050385964223300779[34] = 0;
   out_7050385964223300779[35] = 0;
   out_7050385964223300779[36] = 0;
   out_7050385964223300779[37] = 0;
   out_7050385964223300779[38] = 0;
   out_7050385964223300779[39] = 0;
   out_7050385964223300779[40] = 0;
   out_7050385964223300779[41] = 0;
   out_7050385964223300779[42] = 0;
   out_7050385964223300779[43] = 0;
   out_7050385964223300779[44] = 1;
   out_7050385964223300779[45] = 0;
   out_7050385964223300779[46] = 0;
   out_7050385964223300779[47] = 1;
   out_7050385964223300779[48] = 0;
   out_7050385964223300779[49] = 0;
   out_7050385964223300779[50] = 0;
   out_7050385964223300779[51] = 0;
   out_7050385964223300779[52] = 0;
   out_7050385964223300779[53] = 0;
}
void h_10(double *state, double *unused, double *out_3119117425062863358) {
   out_3119117425062863358[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_3119117425062863358[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_3119117425062863358[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_99955993797271155) {
   out_99955993797271155[0] = 0;
   out_99955993797271155[1] = 9.8100000000000005*cos(state[1]);
   out_99955993797271155[2] = 0;
   out_99955993797271155[3] = 0;
   out_99955993797271155[4] = -state[8];
   out_99955993797271155[5] = state[7];
   out_99955993797271155[6] = 0;
   out_99955993797271155[7] = state[5];
   out_99955993797271155[8] = -state[4];
   out_99955993797271155[9] = 0;
   out_99955993797271155[10] = 0;
   out_99955993797271155[11] = 0;
   out_99955993797271155[12] = 1;
   out_99955993797271155[13] = 0;
   out_99955993797271155[14] = 0;
   out_99955993797271155[15] = 1;
   out_99955993797271155[16] = 0;
   out_99955993797271155[17] = 0;
   out_99955993797271155[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_99955993797271155[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_99955993797271155[20] = 0;
   out_99955993797271155[21] = state[8];
   out_99955993797271155[22] = 0;
   out_99955993797271155[23] = -state[6];
   out_99955993797271155[24] = -state[5];
   out_99955993797271155[25] = 0;
   out_99955993797271155[26] = state[3];
   out_99955993797271155[27] = 0;
   out_99955993797271155[28] = 0;
   out_99955993797271155[29] = 0;
   out_99955993797271155[30] = 0;
   out_99955993797271155[31] = 1;
   out_99955993797271155[32] = 0;
   out_99955993797271155[33] = 0;
   out_99955993797271155[34] = 1;
   out_99955993797271155[35] = 0;
   out_99955993797271155[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_99955993797271155[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_99955993797271155[38] = 0;
   out_99955993797271155[39] = -state[7];
   out_99955993797271155[40] = state[6];
   out_99955993797271155[41] = 0;
   out_99955993797271155[42] = state[4];
   out_99955993797271155[43] = -state[3];
   out_99955993797271155[44] = 0;
   out_99955993797271155[45] = 0;
   out_99955993797271155[46] = 0;
   out_99955993797271155[47] = 0;
   out_99955993797271155[48] = 0;
   out_99955993797271155[49] = 0;
   out_99955993797271155[50] = 1;
   out_99955993797271155[51] = 0;
   out_99955993797271155[52] = 0;
   out_99955993797271155[53] = 1;
}
void h_13(double *state, double *unused, double *out_6728321648163015303) {
   out_6728321648163015303[0] = state[3];
   out_6728321648163015303[1] = state[4];
   out_6728321648163015303[2] = state[5];
}
void H_13(double *state, double *unused, double *out_3838112138890967978) {
   out_3838112138890967978[0] = 0;
   out_3838112138890967978[1] = 0;
   out_3838112138890967978[2] = 0;
   out_3838112138890967978[3] = 1;
   out_3838112138890967978[4] = 0;
   out_3838112138890967978[5] = 0;
   out_3838112138890967978[6] = 0;
   out_3838112138890967978[7] = 0;
   out_3838112138890967978[8] = 0;
   out_3838112138890967978[9] = 0;
   out_3838112138890967978[10] = 0;
   out_3838112138890967978[11] = 0;
   out_3838112138890967978[12] = 0;
   out_3838112138890967978[13] = 0;
   out_3838112138890967978[14] = 0;
   out_3838112138890967978[15] = 0;
   out_3838112138890967978[16] = 0;
   out_3838112138890967978[17] = 0;
   out_3838112138890967978[18] = 0;
   out_3838112138890967978[19] = 0;
   out_3838112138890967978[20] = 0;
   out_3838112138890967978[21] = 0;
   out_3838112138890967978[22] = 1;
   out_3838112138890967978[23] = 0;
   out_3838112138890967978[24] = 0;
   out_3838112138890967978[25] = 0;
   out_3838112138890967978[26] = 0;
   out_3838112138890967978[27] = 0;
   out_3838112138890967978[28] = 0;
   out_3838112138890967978[29] = 0;
   out_3838112138890967978[30] = 0;
   out_3838112138890967978[31] = 0;
   out_3838112138890967978[32] = 0;
   out_3838112138890967978[33] = 0;
   out_3838112138890967978[34] = 0;
   out_3838112138890967978[35] = 0;
   out_3838112138890967978[36] = 0;
   out_3838112138890967978[37] = 0;
   out_3838112138890967978[38] = 0;
   out_3838112138890967978[39] = 0;
   out_3838112138890967978[40] = 0;
   out_3838112138890967978[41] = 1;
   out_3838112138890967978[42] = 0;
   out_3838112138890967978[43] = 0;
   out_3838112138890967978[44] = 0;
   out_3838112138890967978[45] = 0;
   out_3838112138890967978[46] = 0;
   out_3838112138890967978[47] = 0;
   out_3838112138890967978[48] = 0;
   out_3838112138890967978[49] = 0;
   out_3838112138890967978[50] = 0;
   out_3838112138890967978[51] = 0;
   out_3838112138890967978[52] = 0;
   out_3838112138890967978[53] = 0;
}
void h_14(double *state, double *unused, double *out_5220023068886232191) {
   out_5220023068886232191[0] = state[6];
   out_5220023068886232191[1] = state[7];
   out_5220023068886232191[2] = state[8];
}
void H_14(double *state, double *unused, double *out_8313569677190878541) {
   out_8313569677190878541[0] = 0;
   out_8313569677190878541[1] = 0;
   out_8313569677190878541[2] = 0;
   out_8313569677190878541[3] = 0;
   out_8313569677190878541[4] = 0;
   out_8313569677190878541[5] = 0;
   out_8313569677190878541[6] = 1;
   out_8313569677190878541[7] = 0;
   out_8313569677190878541[8] = 0;
   out_8313569677190878541[9] = 0;
   out_8313569677190878541[10] = 0;
   out_8313569677190878541[11] = 0;
   out_8313569677190878541[12] = 0;
   out_8313569677190878541[13] = 0;
   out_8313569677190878541[14] = 0;
   out_8313569677190878541[15] = 0;
   out_8313569677190878541[16] = 0;
   out_8313569677190878541[17] = 0;
   out_8313569677190878541[18] = 0;
   out_8313569677190878541[19] = 0;
   out_8313569677190878541[20] = 0;
   out_8313569677190878541[21] = 0;
   out_8313569677190878541[22] = 0;
   out_8313569677190878541[23] = 0;
   out_8313569677190878541[24] = 0;
   out_8313569677190878541[25] = 1;
   out_8313569677190878541[26] = 0;
   out_8313569677190878541[27] = 0;
   out_8313569677190878541[28] = 0;
   out_8313569677190878541[29] = 0;
   out_8313569677190878541[30] = 0;
   out_8313569677190878541[31] = 0;
   out_8313569677190878541[32] = 0;
   out_8313569677190878541[33] = 0;
   out_8313569677190878541[34] = 0;
   out_8313569677190878541[35] = 0;
   out_8313569677190878541[36] = 0;
   out_8313569677190878541[37] = 0;
   out_8313569677190878541[38] = 0;
   out_8313569677190878541[39] = 0;
   out_8313569677190878541[40] = 0;
   out_8313569677190878541[41] = 0;
   out_8313569677190878541[42] = 0;
   out_8313569677190878541[43] = 0;
   out_8313569677190878541[44] = 1;
   out_8313569677190878541[45] = 0;
   out_8313569677190878541[46] = 0;
   out_8313569677190878541[47] = 0;
   out_8313569677190878541[48] = 0;
   out_8313569677190878541[49] = 0;
   out_8313569677190878541[50] = 0;
   out_8313569677190878541[51] = 0;
   out_8313569677190878541[52] = 0;
   out_8313569677190878541[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_7394057566307680904) {
  err_fun(nom_x, delta_x, out_7394057566307680904);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_1250221519122191413) {
  inv_err_fun(nom_x, true_x, out_1250221519122191413);
}
void pose_H_mod_fun(double *state, double *out_1893975701834520563) {
  H_mod_fun(state, out_1893975701834520563);
}
void pose_f_fun(double *state, double dt, double *out_891829569218287063) {
  f_fun(state,  dt, out_891829569218287063);
}
void pose_F_fun(double *state, double dt, double *out_5620913704230134522) {
  F_fun(state,  dt, out_5620913704230134522);
}
void pose_h_4(double *state, double *unused, double *out_3600328339184617472) {
  h_4(state, unused, out_3600328339184617472);
}
void pose_H_4(double *state, double *unused, double *out_7050385964223300779) {
  H_4(state, unused, out_7050385964223300779);
}
void pose_h_10(double *state, double *unused, double *out_3119117425062863358) {
  h_10(state, unused, out_3119117425062863358);
}
void pose_H_10(double *state, double *unused, double *out_99955993797271155) {
  H_10(state, unused, out_99955993797271155);
}
void pose_h_13(double *state, double *unused, double *out_6728321648163015303) {
  h_13(state, unused, out_6728321648163015303);
}
void pose_H_13(double *state, double *unused, double *out_3838112138890967978) {
  H_13(state, unused, out_3838112138890967978);
}
void pose_h_14(double *state, double *unused, double *out_5220023068886232191) {
  h_14(state, unused, out_5220023068886232191);
}
void pose_H_14(double *state, double *unused, double *out_8313569677190878541) {
  H_14(state, unused, out_8313569677190878541);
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
