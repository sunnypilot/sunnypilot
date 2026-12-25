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
void err_fun(double *nom_x, double *delta_x, double *out_5160249134488244657) {
   out_5160249134488244657[0] = delta_x[0] + nom_x[0];
   out_5160249134488244657[1] = delta_x[1] + nom_x[1];
   out_5160249134488244657[2] = delta_x[2] + nom_x[2];
   out_5160249134488244657[3] = delta_x[3] + nom_x[3];
   out_5160249134488244657[4] = delta_x[4] + nom_x[4];
   out_5160249134488244657[5] = delta_x[5] + nom_x[5];
   out_5160249134488244657[6] = delta_x[6] + nom_x[6];
   out_5160249134488244657[7] = delta_x[7] + nom_x[7];
   out_5160249134488244657[8] = delta_x[8] + nom_x[8];
   out_5160249134488244657[9] = delta_x[9] + nom_x[9];
   out_5160249134488244657[10] = delta_x[10] + nom_x[10];
   out_5160249134488244657[11] = delta_x[11] + nom_x[11];
   out_5160249134488244657[12] = delta_x[12] + nom_x[12];
   out_5160249134488244657[13] = delta_x[13] + nom_x[13];
   out_5160249134488244657[14] = delta_x[14] + nom_x[14];
   out_5160249134488244657[15] = delta_x[15] + nom_x[15];
   out_5160249134488244657[16] = delta_x[16] + nom_x[16];
   out_5160249134488244657[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_408294236146665941) {
   out_408294236146665941[0] = -nom_x[0] + true_x[0];
   out_408294236146665941[1] = -nom_x[1] + true_x[1];
   out_408294236146665941[2] = -nom_x[2] + true_x[2];
   out_408294236146665941[3] = -nom_x[3] + true_x[3];
   out_408294236146665941[4] = -nom_x[4] + true_x[4];
   out_408294236146665941[5] = -nom_x[5] + true_x[5];
   out_408294236146665941[6] = -nom_x[6] + true_x[6];
   out_408294236146665941[7] = -nom_x[7] + true_x[7];
   out_408294236146665941[8] = -nom_x[8] + true_x[8];
   out_408294236146665941[9] = -nom_x[9] + true_x[9];
   out_408294236146665941[10] = -nom_x[10] + true_x[10];
   out_408294236146665941[11] = -nom_x[11] + true_x[11];
   out_408294236146665941[12] = -nom_x[12] + true_x[12];
   out_408294236146665941[13] = -nom_x[13] + true_x[13];
   out_408294236146665941[14] = -nom_x[14] + true_x[14];
   out_408294236146665941[15] = -nom_x[15] + true_x[15];
   out_408294236146665941[16] = -nom_x[16] + true_x[16];
   out_408294236146665941[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_8273630845917296206) {
   out_8273630845917296206[0] = 1.0;
   out_8273630845917296206[1] = 0.0;
   out_8273630845917296206[2] = 0.0;
   out_8273630845917296206[3] = 0.0;
   out_8273630845917296206[4] = 0.0;
   out_8273630845917296206[5] = 0.0;
   out_8273630845917296206[6] = 0.0;
   out_8273630845917296206[7] = 0.0;
   out_8273630845917296206[8] = 0.0;
   out_8273630845917296206[9] = 0.0;
   out_8273630845917296206[10] = 0.0;
   out_8273630845917296206[11] = 0.0;
   out_8273630845917296206[12] = 0.0;
   out_8273630845917296206[13] = 0.0;
   out_8273630845917296206[14] = 0.0;
   out_8273630845917296206[15] = 0.0;
   out_8273630845917296206[16] = 0.0;
   out_8273630845917296206[17] = 0.0;
   out_8273630845917296206[18] = 0.0;
   out_8273630845917296206[19] = 1.0;
   out_8273630845917296206[20] = 0.0;
   out_8273630845917296206[21] = 0.0;
   out_8273630845917296206[22] = 0.0;
   out_8273630845917296206[23] = 0.0;
   out_8273630845917296206[24] = 0.0;
   out_8273630845917296206[25] = 0.0;
   out_8273630845917296206[26] = 0.0;
   out_8273630845917296206[27] = 0.0;
   out_8273630845917296206[28] = 0.0;
   out_8273630845917296206[29] = 0.0;
   out_8273630845917296206[30] = 0.0;
   out_8273630845917296206[31] = 0.0;
   out_8273630845917296206[32] = 0.0;
   out_8273630845917296206[33] = 0.0;
   out_8273630845917296206[34] = 0.0;
   out_8273630845917296206[35] = 0.0;
   out_8273630845917296206[36] = 0.0;
   out_8273630845917296206[37] = 0.0;
   out_8273630845917296206[38] = 1.0;
   out_8273630845917296206[39] = 0.0;
   out_8273630845917296206[40] = 0.0;
   out_8273630845917296206[41] = 0.0;
   out_8273630845917296206[42] = 0.0;
   out_8273630845917296206[43] = 0.0;
   out_8273630845917296206[44] = 0.0;
   out_8273630845917296206[45] = 0.0;
   out_8273630845917296206[46] = 0.0;
   out_8273630845917296206[47] = 0.0;
   out_8273630845917296206[48] = 0.0;
   out_8273630845917296206[49] = 0.0;
   out_8273630845917296206[50] = 0.0;
   out_8273630845917296206[51] = 0.0;
   out_8273630845917296206[52] = 0.0;
   out_8273630845917296206[53] = 0.0;
   out_8273630845917296206[54] = 0.0;
   out_8273630845917296206[55] = 0.0;
   out_8273630845917296206[56] = 0.0;
   out_8273630845917296206[57] = 1.0;
   out_8273630845917296206[58] = 0.0;
   out_8273630845917296206[59] = 0.0;
   out_8273630845917296206[60] = 0.0;
   out_8273630845917296206[61] = 0.0;
   out_8273630845917296206[62] = 0.0;
   out_8273630845917296206[63] = 0.0;
   out_8273630845917296206[64] = 0.0;
   out_8273630845917296206[65] = 0.0;
   out_8273630845917296206[66] = 0.0;
   out_8273630845917296206[67] = 0.0;
   out_8273630845917296206[68] = 0.0;
   out_8273630845917296206[69] = 0.0;
   out_8273630845917296206[70] = 0.0;
   out_8273630845917296206[71] = 0.0;
   out_8273630845917296206[72] = 0.0;
   out_8273630845917296206[73] = 0.0;
   out_8273630845917296206[74] = 0.0;
   out_8273630845917296206[75] = 0.0;
   out_8273630845917296206[76] = 1.0;
   out_8273630845917296206[77] = 0.0;
   out_8273630845917296206[78] = 0.0;
   out_8273630845917296206[79] = 0.0;
   out_8273630845917296206[80] = 0.0;
   out_8273630845917296206[81] = 0.0;
   out_8273630845917296206[82] = 0.0;
   out_8273630845917296206[83] = 0.0;
   out_8273630845917296206[84] = 0.0;
   out_8273630845917296206[85] = 0.0;
   out_8273630845917296206[86] = 0.0;
   out_8273630845917296206[87] = 0.0;
   out_8273630845917296206[88] = 0.0;
   out_8273630845917296206[89] = 0.0;
   out_8273630845917296206[90] = 0.0;
   out_8273630845917296206[91] = 0.0;
   out_8273630845917296206[92] = 0.0;
   out_8273630845917296206[93] = 0.0;
   out_8273630845917296206[94] = 0.0;
   out_8273630845917296206[95] = 1.0;
   out_8273630845917296206[96] = 0.0;
   out_8273630845917296206[97] = 0.0;
   out_8273630845917296206[98] = 0.0;
   out_8273630845917296206[99] = 0.0;
   out_8273630845917296206[100] = 0.0;
   out_8273630845917296206[101] = 0.0;
   out_8273630845917296206[102] = 0.0;
   out_8273630845917296206[103] = 0.0;
   out_8273630845917296206[104] = 0.0;
   out_8273630845917296206[105] = 0.0;
   out_8273630845917296206[106] = 0.0;
   out_8273630845917296206[107] = 0.0;
   out_8273630845917296206[108] = 0.0;
   out_8273630845917296206[109] = 0.0;
   out_8273630845917296206[110] = 0.0;
   out_8273630845917296206[111] = 0.0;
   out_8273630845917296206[112] = 0.0;
   out_8273630845917296206[113] = 0.0;
   out_8273630845917296206[114] = 1.0;
   out_8273630845917296206[115] = 0.0;
   out_8273630845917296206[116] = 0.0;
   out_8273630845917296206[117] = 0.0;
   out_8273630845917296206[118] = 0.0;
   out_8273630845917296206[119] = 0.0;
   out_8273630845917296206[120] = 0.0;
   out_8273630845917296206[121] = 0.0;
   out_8273630845917296206[122] = 0.0;
   out_8273630845917296206[123] = 0.0;
   out_8273630845917296206[124] = 0.0;
   out_8273630845917296206[125] = 0.0;
   out_8273630845917296206[126] = 0.0;
   out_8273630845917296206[127] = 0.0;
   out_8273630845917296206[128] = 0.0;
   out_8273630845917296206[129] = 0.0;
   out_8273630845917296206[130] = 0.0;
   out_8273630845917296206[131] = 0.0;
   out_8273630845917296206[132] = 0.0;
   out_8273630845917296206[133] = 1.0;
   out_8273630845917296206[134] = 0.0;
   out_8273630845917296206[135] = 0.0;
   out_8273630845917296206[136] = 0.0;
   out_8273630845917296206[137] = 0.0;
   out_8273630845917296206[138] = 0.0;
   out_8273630845917296206[139] = 0.0;
   out_8273630845917296206[140] = 0.0;
   out_8273630845917296206[141] = 0.0;
   out_8273630845917296206[142] = 0.0;
   out_8273630845917296206[143] = 0.0;
   out_8273630845917296206[144] = 0.0;
   out_8273630845917296206[145] = 0.0;
   out_8273630845917296206[146] = 0.0;
   out_8273630845917296206[147] = 0.0;
   out_8273630845917296206[148] = 0.0;
   out_8273630845917296206[149] = 0.0;
   out_8273630845917296206[150] = 0.0;
   out_8273630845917296206[151] = 0.0;
   out_8273630845917296206[152] = 1.0;
   out_8273630845917296206[153] = 0.0;
   out_8273630845917296206[154] = 0.0;
   out_8273630845917296206[155] = 0.0;
   out_8273630845917296206[156] = 0.0;
   out_8273630845917296206[157] = 0.0;
   out_8273630845917296206[158] = 0.0;
   out_8273630845917296206[159] = 0.0;
   out_8273630845917296206[160] = 0.0;
   out_8273630845917296206[161] = 0.0;
   out_8273630845917296206[162] = 0.0;
   out_8273630845917296206[163] = 0.0;
   out_8273630845917296206[164] = 0.0;
   out_8273630845917296206[165] = 0.0;
   out_8273630845917296206[166] = 0.0;
   out_8273630845917296206[167] = 0.0;
   out_8273630845917296206[168] = 0.0;
   out_8273630845917296206[169] = 0.0;
   out_8273630845917296206[170] = 0.0;
   out_8273630845917296206[171] = 1.0;
   out_8273630845917296206[172] = 0.0;
   out_8273630845917296206[173] = 0.0;
   out_8273630845917296206[174] = 0.0;
   out_8273630845917296206[175] = 0.0;
   out_8273630845917296206[176] = 0.0;
   out_8273630845917296206[177] = 0.0;
   out_8273630845917296206[178] = 0.0;
   out_8273630845917296206[179] = 0.0;
   out_8273630845917296206[180] = 0.0;
   out_8273630845917296206[181] = 0.0;
   out_8273630845917296206[182] = 0.0;
   out_8273630845917296206[183] = 0.0;
   out_8273630845917296206[184] = 0.0;
   out_8273630845917296206[185] = 0.0;
   out_8273630845917296206[186] = 0.0;
   out_8273630845917296206[187] = 0.0;
   out_8273630845917296206[188] = 0.0;
   out_8273630845917296206[189] = 0.0;
   out_8273630845917296206[190] = 1.0;
   out_8273630845917296206[191] = 0.0;
   out_8273630845917296206[192] = 0.0;
   out_8273630845917296206[193] = 0.0;
   out_8273630845917296206[194] = 0.0;
   out_8273630845917296206[195] = 0.0;
   out_8273630845917296206[196] = 0.0;
   out_8273630845917296206[197] = 0.0;
   out_8273630845917296206[198] = 0.0;
   out_8273630845917296206[199] = 0.0;
   out_8273630845917296206[200] = 0.0;
   out_8273630845917296206[201] = 0.0;
   out_8273630845917296206[202] = 0.0;
   out_8273630845917296206[203] = 0.0;
   out_8273630845917296206[204] = 0.0;
   out_8273630845917296206[205] = 0.0;
   out_8273630845917296206[206] = 0.0;
   out_8273630845917296206[207] = 0.0;
   out_8273630845917296206[208] = 0.0;
   out_8273630845917296206[209] = 1.0;
   out_8273630845917296206[210] = 0.0;
   out_8273630845917296206[211] = 0.0;
   out_8273630845917296206[212] = 0.0;
   out_8273630845917296206[213] = 0.0;
   out_8273630845917296206[214] = 0.0;
   out_8273630845917296206[215] = 0.0;
   out_8273630845917296206[216] = 0.0;
   out_8273630845917296206[217] = 0.0;
   out_8273630845917296206[218] = 0.0;
   out_8273630845917296206[219] = 0.0;
   out_8273630845917296206[220] = 0.0;
   out_8273630845917296206[221] = 0.0;
   out_8273630845917296206[222] = 0.0;
   out_8273630845917296206[223] = 0.0;
   out_8273630845917296206[224] = 0.0;
   out_8273630845917296206[225] = 0.0;
   out_8273630845917296206[226] = 0.0;
   out_8273630845917296206[227] = 0.0;
   out_8273630845917296206[228] = 1.0;
   out_8273630845917296206[229] = 0.0;
   out_8273630845917296206[230] = 0.0;
   out_8273630845917296206[231] = 0.0;
   out_8273630845917296206[232] = 0.0;
   out_8273630845917296206[233] = 0.0;
   out_8273630845917296206[234] = 0.0;
   out_8273630845917296206[235] = 0.0;
   out_8273630845917296206[236] = 0.0;
   out_8273630845917296206[237] = 0.0;
   out_8273630845917296206[238] = 0.0;
   out_8273630845917296206[239] = 0.0;
   out_8273630845917296206[240] = 0.0;
   out_8273630845917296206[241] = 0.0;
   out_8273630845917296206[242] = 0.0;
   out_8273630845917296206[243] = 0.0;
   out_8273630845917296206[244] = 0.0;
   out_8273630845917296206[245] = 0.0;
   out_8273630845917296206[246] = 0.0;
   out_8273630845917296206[247] = 1.0;
   out_8273630845917296206[248] = 0.0;
   out_8273630845917296206[249] = 0.0;
   out_8273630845917296206[250] = 0.0;
   out_8273630845917296206[251] = 0.0;
   out_8273630845917296206[252] = 0.0;
   out_8273630845917296206[253] = 0.0;
   out_8273630845917296206[254] = 0.0;
   out_8273630845917296206[255] = 0.0;
   out_8273630845917296206[256] = 0.0;
   out_8273630845917296206[257] = 0.0;
   out_8273630845917296206[258] = 0.0;
   out_8273630845917296206[259] = 0.0;
   out_8273630845917296206[260] = 0.0;
   out_8273630845917296206[261] = 0.0;
   out_8273630845917296206[262] = 0.0;
   out_8273630845917296206[263] = 0.0;
   out_8273630845917296206[264] = 0.0;
   out_8273630845917296206[265] = 0.0;
   out_8273630845917296206[266] = 1.0;
   out_8273630845917296206[267] = 0.0;
   out_8273630845917296206[268] = 0.0;
   out_8273630845917296206[269] = 0.0;
   out_8273630845917296206[270] = 0.0;
   out_8273630845917296206[271] = 0.0;
   out_8273630845917296206[272] = 0.0;
   out_8273630845917296206[273] = 0.0;
   out_8273630845917296206[274] = 0.0;
   out_8273630845917296206[275] = 0.0;
   out_8273630845917296206[276] = 0.0;
   out_8273630845917296206[277] = 0.0;
   out_8273630845917296206[278] = 0.0;
   out_8273630845917296206[279] = 0.0;
   out_8273630845917296206[280] = 0.0;
   out_8273630845917296206[281] = 0.0;
   out_8273630845917296206[282] = 0.0;
   out_8273630845917296206[283] = 0.0;
   out_8273630845917296206[284] = 0.0;
   out_8273630845917296206[285] = 1.0;
   out_8273630845917296206[286] = 0.0;
   out_8273630845917296206[287] = 0.0;
   out_8273630845917296206[288] = 0.0;
   out_8273630845917296206[289] = 0.0;
   out_8273630845917296206[290] = 0.0;
   out_8273630845917296206[291] = 0.0;
   out_8273630845917296206[292] = 0.0;
   out_8273630845917296206[293] = 0.0;
   out_8273630845917296206[294] = 0.0;
   out_8273630845917296206[295] = 0.0;
   out_8273630845917296206[296] = 0.0;
   out_8273630845917296206[297] = 0.0;
   out_8273630845917296206[298] = 0.0;
   out_8273630845917296206[299] = 0.0;
   out_8273630845917296206[300] = 0.0;
   out_8273630845917296206[301] = 0.0;
   out_8273630845917296206[302] = 0.0;
   out_8273630845917296206[303] = 0.0;
   out_8273630845917296206[304] = 1.0;
   out_8273630845917296206[305] = 0.0;
   out_8273630845917296206[306] = 0.0;
   out_8273630845917296206[307] = 0.0;
   out_8273630845917296206[308] = 0.0;
   out_8273630845917296206[309] = 0.0;
   out_8273630845917296206[310] = 0.0;
   out_8273630845917296206[311] = 0.0;
   out_8273630845917296206[312] = 0.0;
   out_8273630845917296206[313] = 0.0;
   out_8273630845917296206[314] = 0.0;
   out_8273630845917296206[315] = 0.0;
   out_8273630845917296206[316] = 0.0;
   out_8273630845917296206[317] = 0.0;
   out_8273630845917296206[318] = 0.0;
   out_8273630845917296206[319] = 0.0;
   out_8273630845917296206[320] = 0.0;
   out_8273630845917296206[321] = 0.0;
   out_8273630845917296206[322] = 0.0;
   out_8273630845917296206[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_7735030434111857916) {
   out_7735030434111857916[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_7735030434111857916[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_7735030434111857916[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_7735030434111857916[3] = dt*state[12] + state[3];
   out_7735030434111857916[4] = dt*state[13] + state[4];
   out_7735030434111857916[5] = dt*state[14] + state[5];
   out_7735030434111857916[6] = state[6];
   out_7735030434111857916[7] = state[7];
   out_7735030434111857916[8] = state[8];
   out_7735030434111857916[9] = state[9];
   out_7735030434111857916[10] = state[10];
   out_7735030434111857916[11] = state[11];
   out_7735030434111857916[12] = state[12];
   out_7735030434111857916[13] = state[13];
   out_7735030434111857916[14] = state[14];
   out_7735030434111857916[15] = state[15];
   out_7735030434111857916[16] = state[16];
   out_7735030434111857916[17] = state[17];
}
void F_fun(double *state, double dt, double *out_1827493253630797797) {
   out_1827493253630797797[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1827493253630797797[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1827493253630797797[2] = 0;
   out_1827493253630797797[3] = 0;
   out_1827493253630797797[4] = 0;
   out_1827493253630797797[5] = 0;
   out_1827493253630797797[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1827493253630797797[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1827493253630797797[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1827493253630797797[9] = 0;
   out_1827493253630797797[10] = 0;
   out_1827493253630797797[11] = 0;
   out_1827493253630797797[12] = 0;
   out_1827493253630797797[13] = 0;
   out_1827493253630797797[14] = 0;
   out_1827493253630797797[15] = 0;
   out_1827493253630797797[16] = 0;
   out_1827493253630797797[17] = 0;
   out_1827493253630797797[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1827493253630797797[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1827493253630797797[20] = 0;
   out_1827493253630797797[21] = 0;
   out_1827493253630797797[22] = 0;
   out_1827493253630797797[23] = 0;
   out_1827493253630797797[24] = 0;
   out_1827493253630797797[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1827493253630797797[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1827493253630797797[27] = 0;
   out_1827493253630797797[28] = 0;
   out_1827493253630797797[29] = 0;
   out_1827493253630797797[30] = 0;
   out_1827493253630797797[31] = 0;
   out_1827493253630797797[32] = 0;
   out_1827493253630797797[33] = 0;
   out_1827493253630797797[34] = 0;
   out_1827493253630797797[35] = 0;
   out_1827493253630797797[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1827493253630797797[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1827493253630797797[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1827493253630797797[39] = 0;
   out_1827493253630797797[40] = 0;
   out_1827493253630797797[41] = 0;
   out_1827493253630797797[42] = 0;
   out_1827493253630797797[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1827493253630797797[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1827493253630797797[45] = 0;
   out_1827493253630797797[46] = 0;
   out_1827493253630797797[47] = 0;
   out_1827493253630797797[48] = 0;
   out_1827493253630797797[49] = 0;
   out_1827493253630797797[50] = 0;
   out_1827493253630797797[51] = 0;
   out_1827493253630797797[52] = 0;
   out_1827493253630797797[53] = 0;
   out_1827493253630797797[54] = 0;
   out_1827493253630797797[55] = 0;
   out_1827493253630797797[56] = 0;
   out_1827493253630797797[57] = 1;
   out_1827493253630797797[58] = 0;
   out_1827493253630797797[59] = 0;
   out_1827493253630797797[60] = 0;
   out_1827493253630797797[61] = 0;
   out_1827493253630797797[62] = 0;
   out_1827493253630797797[63] = 0;
   out_1827493253630797797[64] = 0;
   out_1827493253630797797[65] = 0;
   out_1827493253630797797[66] = dt;
   out_1827493253630797797[67] = 0;
   out_1827493253630797797[68] = 0;
   out_1827493253630797797[69] = 0;
   out_1827493253630797797[70] = 0;
   out_1827493253630797797[71] = 0;
   out_1827493253630797797[72] = 0;
   out_1827493253630797797[73] = 0;
   out_1827493253630797797[74] = 0;
   out_1827493253630797797[75] = 0;
   out_1827493253630797797[76] = 1;
   out_1827493253630797797[77] = 0;
   out_1827493253630797797[78] = 0;
   out_1827493253630797797[79] = 0;
   out_1827493253630797797[80] = 0;
   out_1827493253630797797[81] = 0;
   out_1827493253630797797[82] = 0;
   out_1827493253630797797[83] = 0;
   out_1827493253630797797[84] = 0;
   out_1827493253630797797[85] = dt;
   out_1827493253630797797[86] = 0;
   out_1827493253630797797[87] = 0;
   out_1827493253630797797[88] = 0;
   out_1827493253630797797[89] = 0;
   out_1827493253630797797[90] = 0;
   out_1827493253630797797[91] = 0;
   out_1827493253630797797[92] = 0;
   out_1827493253630797797[93] = 0;
   out_1827493253630797797[94] = 0;
   out_1827493253630797797[95] = 1;
   out_1827493253630797797[96] = 0;
   out_1827493253630797797[97] = 0;
   out_1827493253630797797[98] = 0;
   out_1827493253630797797[99] = 0;
   out_1827493253630797797[100] = 0;
   out_1827493253630797797[101] = 0;
   out_1827493253630797797[102] = 0;
   out_1827493253630797797[103] = 0;
   out_1827493253630797797[104] = dt;
   out_1827493253630797797[105] = 0;
   out_1827493253630797797[106] = 0;
   out_1827493253630797797[107] = 0;
   out_1827493253630797797[108] = 0;
   out_1827493253630797797[109] = 0;
   out_1827493253630797797[110] = 0;
   out_1827493253630797797[111] = 0;
   out_1827493253630797797[112] = 0;
   out_1827493253630797797[113] = 0;
   out_1827493253630797797[114] = 1;
   out_1827493253630797797[115] = 0;
   out_1827493253630797797[116] = 0;
   out_1827493253630797797[117] = 0;
   out_1827493253630797797[118] = 0;
   out_1827493253630797797[119] = 0;
   out_1827493253630797797[120] = 0;
   out_1827493253630797797[121] = 0;
   out_1827493253630797797[122] = 0;
   out_1827493253630797797[123] = 0;
   out_1827493253630797797[124] = 0;
   out_1827493253630797797[125] = 0;
   out_1827493253630797797[126] = 0;
   out_1827493253630797797[127] = 0;
   out_1827493253630797797[128] = 0;
   out_1827493253630797797[129] = 0;
   out_1827493253630797797[130] = 0;
   out_1827493253630797797[131] = 0;
   out_1827493253630797797[132] = 0;
   out_1827493253630797797[133] = 1;
   out_1827493253630797797[134] = 0;
   out_1827493253630797797[135] = 0;
   out_1827493253630797797[136] = 0;
   out_1827493253630797797[137] = 0;
   out_1827493253630797797[138] = 0;
   out_1827493253630797797[139] = 0;
   out_1827493253630797797[140] = 0;
   out_1827493253630797797[141] = 0;
   out_1827493253630797797[142] = 0;
   out_1827493253630797797[143] = 0;
   out_1827493253630797797[144] = 0;
   out_1827493253630797797[145] = 0;
   out_1827493253630797797[146] = 0;
   out_1827493253630797797[147] = 0;
   out_1827493253630797797[148] = 0;
   out_1827493253630797797[149] = 0;
   out_1827493253630797797[150] = 0;
   out_1827493253630797797[151] = 0;
   out_1827493253630797797[152] = 1;
   out_1827493253630797797[153] = 0;
   out_1827493253630797797[154] = 0;
   out_1827493253630797797[155] = 0;
   out_1827493253630797797[156] = 0;
   out_1827493253630797797[157] = 0;
   out_1827493253630797797[158] = 0;
   out_1827493253630797797[159] = 0;
   out_1827493253630797797[160] = 0;
   out_1827493253630797797[161] = 0;
   out_1827493253630797797[162] = 0;
   out_1827493253630797797[163] = 0;
   out_1827493253630797797[164] = 0;
   out_1827493253630797797[165] = 0;
   out_1827493253630797797[166] = 0;
   out_1827493253630797797[167] = 0;
   out_1827493253630797797[168] = 0;
   out_1827493253630797797[169] = 0;
   out_1827493253630797797[170] = 0;
   out_1827493253630797797[171] = 1;
   out_1827493253630797797[172] = 0;
   out_1827493253630797797[173] = 0;
   out_1827493253630797797[174] = 0;
   out_1827493253630797797[175] = 0;
   out_1827493253630797797[176] = 0;
   out_1827493253630797797[177] = 0;
   out_1827493253630797797[178] = 0;
   out_1827493253630797797[179] = 0;
   out_1827493253630797797[180] = 0;
   out_1827493253630797797[181] = 0;
   out_1827493253630797797[182] = 0;
   out_1827493253630797797[183] = 0;
   out_1827493253630797797[184] = 0;
   out_1827493253630797797[185] = 0;
   out_1827493253630797797[186] = 0;
   out_1827493253630797797[187] = 0;
   out_1827493253630797797[188] = 0;
   out_1827493253630797797[189] = 0;
   out_1827493253630797797[190] = 1;
   out_1827493253630797797[191] = 0;
   out_1827493253630797797[192] = 0;
   out_1827493253630797797[193] = 0;
   out_1827493253630797797[194] = 0;
   out_1827493253630797797[195] = 0;
   out_1827493253630797797[196] = 0;
   out_1827493253630797797[197] = 0;
   out_1827493253630797797[198] = 0;
   out_1827493253630797797[199] = 0;
   out_1827493253630797797[200] = 0;
   out_1827493253630797797[201] = 0;
   out_1827493253630797797[202] = 0;
   out_1827493253630797797[203] = 0;
   out_1827493253630797797[204] = 0;
   out_1827493253630797797[205] = 0;
   out_1827493253630797797[206] = 0;
   out_1827493253630797797[207] = 0;
   out_1827493253630797797[208] = 0;
   out_1827493253630797797[209] = 1;
   out_1827493253630797797[210] = 0;
   out_1827493253630797797[211] = 0;
   out_1827493253630797797[212] = 0;
   out_1827493253630797797[213] = 0;
   out_1827493253630797797[214] = 0;
   out_1827493253630797797[215] = 0;
   out_1827493253630797797[216] = 0;
   out_1827493253630797797[217] = 0;
   out_1827493253630797797[218] = 0;
   out_1827493253630797797[219] = 0;
   out_1827493253630797797[220] = 0;
   out_1827493253630797797[221] = 0;
   out_1827493253630797797[222] = 0;
   out_1827493253630797797[223] = 0;
   out_1827493253630797797[224] = 0;
   out_1827493253630797797[225] = 0;
   out_1827493253630797797[226] = 0;
   out_1827493253630797797[227] = 0;
   out_1827493253630797797[228] = 1;
   out_1827493253630797797[229] = 0;
   out_1827493253630797797[230] = 0;
   out_1827493253630797797[231] = 0;
   out_1827493253630797797[232] = 0;
   out_1827493253630797797[233] = 0;
   out_1827493253630797797[234] = 0;
   out_1827493253630797797[235] = 0;
   out_1827493253630797797[236] = 0;
   out_1827493253630797797[237] = 0;
   out_1827493253630797797[238] = 0;
   out_1827493253630797797[239] = 0;
   out_1827493253630797797[240] = 0;
   out_1827493253630797797[241] = 0;
   out_1827493253630797797[242] = 0;
   out_1827493253630797797[243] = 0;
   out_1827493253630797797[244] = 0;
   out_1827493253630797797[245] = 0;
   out_1827493253630797797[246] = 0;
   out_1827493253630797797[247] = 1;
   out_1827493253630797797[248] = 0;
   out_1827493253630797797[249] = 0;
   out_1827493253630797797[250] = 0;
   out_1827493253630797797[251] = 0;
   out_1827493253630797797[252] = 0;
   out_1827493253630797797[253] = 0;
   out_1827493253630797797[254] = 0;
   out_1827493253630797797[255] = 0;
   out_1827493253630797797[256] = 0;
   out_1827493253630797797[257] = 0;
   out_1827493253630797797[258] = 0;
   out_1827493253630797797[259] = 0;
   out_1827493253630797797[260] = 0;
   out_1827493253630797797[261] = 0;
   out_1827493253630797797[262] = 0;
   out_1827493253630797797[263] = 0;
   out_1827493253630797797[264] = 0;
   out_1827493253630797797[265] = 0;
   out_1827493253630797797[266] = 1;
   out_1827493253630797797[267] = 0;
   out_1827493253630797797[268] = 0;
   out_1827493253630797797[269] = 0;
   out_1827493253630797797[270] = 0;
   out_1827493253630797797[271] = 0;
   out_1827493253630797797[272] = 0;
   out_1827493253630797797[273] = 0;
   out_1827493253630797797[274] = 0;
   out_1827493253630797797[275] = 0;
   out_1827493253630797797[276] = 0;
   out_1827493253630797797[277] = 0;
   out_1827493253630797797[278] = 0;
   out_1827493253630797797[279] = 0;
   out_1827493253630797797[280] = 0;
   out_1827493253630797797[281] = 0;
   out_1827493253630797797[282] = 0;
   out_1827493253630797797[283] = 0;
   out_1827493253630797797[284] = 0;
   out_1827493253630797797[285] = 1;
   out_1827493253630797797[286] = 0;
   out_1827493253630797797[287] = 0;
   out_1827493253630797797[288] = 0;
   out_1827493253630797797[289] = 0;
   out_1827493253630797797[290] = 0;
   out_1827493253630797797[291] = 0;
   out_1827493253630797797[292] = 0;
   out_1827493253630797797[293] = 0;
   out_1827493253630797797[294] = 0;
   out_1827493253630797797[295] = 0;
   out_1827493253630797797[296] = 0;
   out_1827493253630797797[297] = 0;
   out_1827493253630797797[298] = 0;
   out_1827493253630797797[299] = 0;
   out_1827493253630797797[300] = 0;
   out_1827493253630797797[301] = 0;
   out_1827493253630797797[302] = 0;
   out_1827493253630797797[303] = 0;
   out_1827493253630797797[304] = 1;
   out_1827493253630797797[305] = 0;
   out_1827493253630797797[306] = 0;
   out_1827493253630797797[307] = 0;
   out_1827493253630797797[308] = 0;
   out_1827493253630797797[309] = 0;
   out_1827493253630797797[310] = 0;
   out_1827493253630797797[311] = 0;
   out_1827493253630797797[312] = 0;
   out_1827493253630797797[313] = 0;
   out_1827493253630797797[314] = 0;
   out_1827493253630797797[315] = 0;
   out_1827493253630797797[316] = 0;
   out_1827493253630797797[317] = 0;
   out_1827493253630797797[318] = 0;
   out_1827493253630797797[319] = 0;
   out_1827493253630797797[320] = 0;
   out_1827493253630797797[321] = 0;
   out_1827493253630797797[322] = 0;
   out_1827493253630797797[323] = 1;
}
void h_4(double *state, double *unused, double *out_4601737194287886514) {
   out_4601737194287886514[0] = state[6] + state[9];
   out_4601737194287886514[1] = state[7] + state[10];
   out_4601737194287886514[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_3659003808987979842) {
   out_3659003808987979842[0] = 0;
   out_3659003808987979842[1] = 0;
   out_3659003808987979842[2] = 0;
   out_3659003808987979842[3] = 0;
   out_3659003808987979842[4] = 0;
   out_3659003808987979842[5] = 0;
   out_3659003808987979842[6] = 1;
   out_3659003808987979842[7] = 0;
   out_3659003808987979842[8] = 0;
   out_3659003808987979842[9] = 1;
   out_3659003808987979842[10] = 0;
   out_3659003808987979842[11] = 0;
   out_3659003808987979842[12] = 0;
   out_3659003808987979842[13] = 0;
   out_3659003808987979842[14] = 0;
   out_3659003808987979842[15] = 0;
   out_3659003808987979842[16] = 0;
   out_3659003808987979842[17] = 0;
   out_3659003808987979842[18] = 0;
   out_3659003808987979842[19] = 0;
   out_3659003808987979842[20] = 0;
   out_3659003808987979842[21] = 0;
   out_3659003808987979842[22] = 0;
   out_3659003808987979842[23] = 0;
   out_3659003808987979842[24] = 0;
   out_3659003808987979842[25] = 1;
   out_3659003808987979842[26] = 0;
   out_3659003808987979842[27] = 0;
   out_3659003808987979842[28] = 1;
   out_3659003808987979842[29] = 0;
   out_3659003808987979842[30] = 0;
   out_3659003808987979842[31] = 0;
   out_3659003808987979842[32] = 0;
   out_3659003808987979842[33] = 0;
   out_3659003808987979842[34] = 0;
   out_3659003808987979842[35] = 0;
   out_3659003808987979842[36] = 0;
   out_3659003808987979842[37] = 0;
   out_3659003808987979842[38] = 0;
   out_3659003808987979842[39] = 0;
   out_3659003808987979842[40] = 0;
   out_3659003808987979842[41] = 0;
   out_3659003808987979842[42] = 0;
   out_3659003808987979842[43] = 0;
   out_3659003808987979842[44] = 1;
   out_3659003808987979842[45] = 0;
   out_3659003808987979842[46] = 0;
   out_3659003808987979842[47] = 1;
   out_3659003808987979842[48] = 0;
   out_3659003808987979842[49] = 0;
   out_3659003808987979842[50] = 0;
   out_3659003808987979842[51] = 0;
   out_3659003808987979842[52] = 0;
   out_3659003808987979842[53] = 0;
}
void h_10(double *state, double *unused, double *out_869866858605915295) {
   out_869866858605915295[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_869866858605915295[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_869866858605915295[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_2523355110017566642) {
   out_2523355110017566642[0] = 0;
   out_2523355110017566642[1] = 9.8100000000000005*cos(state[1]);
   out_2523355110017566642[2] = 0;
   out_2523355110017566642[3] = 0;
   out_2523355110017566642[4] = -state[8];
   out_2523355110017566642[5] = state[7];
   out_2523355110017566642[6] = 0;
   out_2523355110017566642[7] = state[5];
   out_2523355110017566642[8] = -state[4];
   out_2523355110017566642[9] = 0;
   out_2523355110017566642[10] = 0;
   out_2523355110017566642[11] = 0;
   out_2523355110017566642[12] = 1;
   out_2523355110017566642[13] = 0;
   out_2523355110017566642[14] = 0;
   out_2523355110017566642[15] = 1;
   out_2523355110017566642[16] = 0;
   out_2523355110017566642[17] = 0;
   out_2523355110017566642[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_2523355110017566642[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_2523355110017566642[20] = 0;
   out_2523355110017566642[21] = state[8];
   out_2523355110017566642[22] = 0;
   out_2523355110017566642[23] = -state[6];
   out_2523355110017566642[24] = -state[5];
   out_2523355110017566642[25] = 0;
   out_2523355110017566642[26] = state[3];
   out_2523355110017566642[27] = 0;
   out_2523355110017566642[28] = 0;
   out_2523355110017566642[29] = 0;
   out_2523355110017566642[30] = 0;
   out_2523355110017566642[31] = 1;
   out_2523355110017566642[32] = 0;
   out_2523355110017566642[33] = 0;
   out_2523355110017566642[34] = 1;
   out_2523355110017566642[35] = 0;
   out_2523355110017566642[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_2523355110017566642[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_2523355110017566642[38] = 0;
   out_2523355110017566642[39] = -state[7];
   out_2523355110017566642[40] = state[6];
   out_2523355110017566642[41] = 0;
   out_2523355110017566642[42] = state[4];
   out_2523355110017566642[43] = -state[3];
   out_2523355110017566642[44] = 0;
   out_2523355110017566642[45] = 0;
   out_2523355110017566642[46] = 0;
   out_2523355110017566642[47] = 0;
   out_2523355110017566642[48] = 0;
   out_2523355110017566642[49] = 0;
   out_2523355110017566642[50] = 1;
   out_2523355110017566642[51] = 0;
   out_2523355110017566642[52] = 0;
   out_2523355110017566642[53] = 1;
}
void h_13(double *state, double *unused, double *out_7329458922404450758) {
   out_7329458922404450758[0] = state[3];
   out_7329458922404450758[1] = state[4];
   out_7329458922404450758[2] = state[5];
}
void H_13(double *state, double *unused, double *out_3951627399328721087) {
   out_3951627399328721087[0] = 0;
   out_3951627399328721087[1] = 0;
   out_3951627399328721087[2] = 0;
   out_3951627399328721087[3] = 1;
   out_3951627399328721087[4] = 0;
   out_3951627399328721087[5] = 0;
   out_3951627399328721087[6] = 0;
   out_3951627399328721087[7] = 0;
   out_3951627399328721087[8] = 0;
   out_3951627399328721087[9] = 0;
   out_3951627399328721087[10] = 0;
   out_3951627399328721087[11] = 0;
   out_3951627399328721087[12] = 0;
   out_3951627399328721087[13] = 0;
   out_3951627399328721087[14] = 0;
   out_3951627399328721087[15] = 0;
   out_3951627399328721087[16] = 0;
   out_3951627399328721087[17] = 0;
   out_3951627399328721087[18] = 0;
   out_3951627399328721087[19] = 0;
   out_3951627399328721087[20] = 0;
   out_3951627399328721087[21] = 0;
   out_3951627399328721087[22] = 1;
   out_3951627399328721087[23] = 0;
   out_3951627399328721087[24] = 0;
   out_3951627399328721087[25] = 0;
   out_3951627399328721087[26] = 0;
   out_3951627399328721087[27] = 0;
   out_3951627399328721087[28] = 0;
   out_3951627399328721087[29] = 0;
   out_3951627399328721087[30] = 0;
   out_3951627399328721087[31] = 0;
   out_3951627399328721087[32] = 0;
   out_3951627399328721087[33] = 0;
   out_3951627399328721087[34] = 0;
   out_3951627399328721087[35] = 0;
   out_3951627399328721087[36] = 0;
   out_3951627399328721087[37] = 0;
   out_3951627399328721087[38] = 0;
   out_3951627399328721087[39] = 0;
   out_3951627399328721087[40] = 0;
   out_3951627399328721087[41] = 1;
   out_3951627399328721087[42] = 0;
   out_3951627399328721087[43] = 0;
   out_3951627399328721087[44] = 0;
   out_3951627399328721087[45] = 0;
   out_3951627399328721087[46] = 0;
   out_3951627399328721087[47] = 0;
   out_3951627399328721087[48] = 0;
   out_3951627399328721087[49] = 0;
   out_3951627399328721087[50] = 0;
   out_3951627399328721087[51] = 0;
   out_3951627399328721087[52] = 0;
   out_3951627399328721087[53] = 0;
}
void h_14(double *state, double *unused, double *out_4711977656316424919) {
   out_4711977656316424919[0] = state[6];
   out_4711977656316424919[1] = state[7];
   out_4711977656316424919[2] = state[8];
}
void H_14(double *state, double *unused, double *out_304237047351504687) {
   out_304237047351504687[0] = 0;
   out_304237047351504687[1] = 0;
   out_304237047351504687[2] = 0;
   out_304237047351504687[3] = 0;
   out_304237047351504687[4] = 0;
   out_304237047351504687[5] = 0;
   out_304237047351504687[6] = 1;
   out_304237047351504687[7] = 0;
   out_304237047351504687[8] = 0;
   out_304237047351504687[9] = 0;
   out_304237047351504687[10] = 0;
   out_304237047351504687[11] = 0;
   out_304237047351504687[12] = 0;
   out_304237047351504687[13] = 0;
   out_304237047351504687[14] = 0;
   out_304237047351504687[15] = 0;
   out_304237047351504687[16] = 0;
   out_304237047351504687[17] = 0;
   out_304237047351504687[18] = 0;
   out_304237047351504687[19] = 0;
   out_304237047351504687[20] = 0;
   out_304237047351504687[21] = 0;
   out_304237047351504687[22] = 0;
   out_304237047351504687[23] = 0;
   out_304237047351504687[24] = 0;
   out_304237047351504687[25] = 1;
   out_304237047351504687[26] = 0;
   out_304237047351504687[27] = 0;
   out_304237047351504687[28] = 0;
   out_304237047351504687[29] = 0;
   out_304237047351504687[30] = 0;
   out_304237047351504687[31] = 0;
   out_304237047351504687[32] = 0;
   out_304237047351504687[33] = 0;
   out_304237047351504687[34] = 0;
   out_304237047351504687[35] = 0;
   out_304237047351504687[36] = 0;
   out_304237047351504687[37] = 0;
   out_304237047351504687[38] = 0;
   out_304237047351504687[39] = 0;
   out_304237047351504687[40] = 0;
   out_304237047351504687[41] = 0;
   out_304237047351504687[42] = 0;
   out_304237047351504687[43] = 0;
   out_304237047351504687[44] = 1;
   out_304237047351504687[45] = 0;
   out_304237047351504687[46] = 0;
   out_304237047351504687[47] = 0;
   out_304237047351504687[48] = 0;
   out_304237047351504687[49] = 0;
   out_304237047351504687[50] = 0;
   out_304237047351504687[51] = 0;
   out_304237047351504687[52] = 0;
   out_304237047351504687[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_5160249134488244657) {
  err_fun(nom_x, delta_x, out_5160249134488244657);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_408294236146665941) {
  inv_err_fun(nom_x, true_x, out_408294236146665941);
}
void pose_H_mod_fun(double *state, double *out_8273630845917296206) {
  H_mod_fun(state, out_8273630845917296206);
}
void pose_f_fun(double *state, double dt, double *out_7735030434111857916) {
  f_fun(state,  dt, out_7735030434111857916);
}
void pose_F_fun(double *state, double dt, double *out_1827493253630797797) {
  F_fun(state,  dt, out_1827493253630797797);
}
void pose_h_4(double *state, double *unused, double *out_4601737194287886514) {
  h_4(state, unused, out_4601737194287886514);
}
void pose_H_4(double *state, double *unused, double *out_3659003808987979842) {
  H_4(state, unused, out_3659003808987979842);
}
void pose_h_10(double *state, double *unused, double *out_869866858605915295) {
  h_10(state, unused, out_869866858605915295);
}
void pose_H_10(double *state, double *unused, double *out_2523355110017566642) {
  H_10(state, unused, out_2523355110017566642);
}
void pose_h_13(double *state, double *unused, double *out_7329458922404450758) {
  h_13(state, unused, out_7329458922404450758);
}
void pose_H_13(double *state, double *unused, double *out_3951627399328721087) {
  H_13(state, unused, out_3951627399328721087);
}
void pose_h_14(double *state, double *unused, double *out_4711977656316424919) {
  h_14(state, unused, out_4711977656316424919);
}
void pose_H_14(double *state, double *unused, double *out_304237047351504687) {
  H_14(state, unused, out_304237047351504687);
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
