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
void err_fun(double *nom_x, double *delta_x, double *out_3603141233841636008) {
   out_3603141233841636008[0] = delta_x[0] + nom_x[0];
   out_3603141233841636008[1] = delta_x[1] + nom_x[1];
   out_3603141233841636008[2] = delta_x[2] + nom_x[2];
   out_3603141233841636008[3] = delta_x[3] + nom_x[3];
   out_3603141233841636008[4] = delta_x[4] + nom_x[4];
   out_3603141233841636008[5] = delta_x[5] + nom_x[5];
   out_3603141233841636008[6] = delta_x[6] + nom_x[6];
   out_3603141233841636008[7] = delta_x[7] + nom_x[7];
   out_3603141233841636008[8] = delta_x[8] + nom_x[8];
   out_3603141233841636008[9] = delta_x[9] + nom_x[9];
   out_3603141233841636008[10] = delta_x[10] + nom_x[10];
   out_3603141233841636008[11] = delta_x[11] + nom_x[11];
   out_3603141233841636008[12] = delta_x[12] + nom_x[12];
   out_3603141233841636008[13] = delta_x[13] + nom_x[13];
   out_3603141233841636008[14] = delta_x[14] + nom_x[14];
   out_3603141233841636008[15] = delta_x[15] + nom_x[15];
   out_3603141233841636008[16] = delta_x[16] + nom_x[16];
   out_3603141233841636008[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_3287067590044294547) {
   out_3287067590044294547[0] = -nom_x[0] + true_x[0];
   out_3287067590044294547[1] = -nom_x[1] + true_x[1];
   out_3287067590044294547[2] = -nom_x[2] + true_x[2];
   out_3287067590044294547[3] = -nom_x[3] + true_x[3];
   out_3287067590044294547[4] = -nom_x[4] + true_x[4];
   out_3287067590044294547[5] = -nom_x[5] + true_x[5];
   out_3287067590044294547[6] = -nom_x[6] + true_x[6];
   out_3287067590044294547[7] = -nom_x[7] + true_x[7];
   out_3287067590044294547[8] = -nom_x[8] + true_x[8];
   out_3287067590044294547[9] = -nom_x[9] + true_x[9];
   out_3287067590044294547[10] = -nom_x[10] + true_x[10];
   out_3287067590044294547[11] = -nom_x[11] + true_x[11];
   out_3287067590044294547[12] = -nom_x[12] + true_x[12];
   out_3287067590044294547[13] = -nom_x[13] + true_x[13];
   out_3287067590044294547[14] = -nom_x[14] + true_x[14];
   out_3287067590044294547[15] = -nom_x[15] + true_x[15];
   out_3287067590044294547[16] = -nom_x[16] + true_x[16];
   out_3287067590044294547[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_1190112393283239584) {
   out_1190112393283239584[0] = 1.0;
   out_1190112393283239584[1] = 0.0;
   out_1190112393283239584[2] = 0.0;
   out_1190112393283239584[3] = 0.0;
   out_1190112393283239584[4] = 0.0;
   out_1190112393283239584[5] = 0.0;
   out_1190112393283239584[6] = 0.0;
   out_1190112393283239584[7] = 0.0;
   out_1190112393283239584[8] = 0.0;
   out_1190112393283239584[9] = 0.0;
   out_1190112393283239584[10] = 0.0;
   out_1190112393283239584[11] = 0.0;
   out_1190112393283239584[12] = 0.0;
   out_1190112393283239584[13] = 0.0;
   out_1190112393283239584[14] = 0.0;
   out_1190112393283239584[15] = 0.0;
   out_1190112393283239584[16] = 0.0;
   out_1190112393283239584[17] = 0.0;
   out_1190112393283239584[18] = 0.0;
   out_1190112393283239584[19] = 1.0;
   out_1190112393283239584[20] = 0.0;
   out_1190112393283239584[21] = 0.0;
   out_1190112393283239584[22] = 0.0;
   out_1190112393283239584[23] = 0.0;
   out_1190112393283239584[24] = 0.0;
   out_1190112393283239584[25] = 0.0;
   out_1190112393283239584[26] = 0.0;
   out_1190112393283239584[27] = 0.0;
   out_1190112393283239584[28] = 0.0;
   out_1190112393283239584[29] = 0.0;
   out_1190112393283239584[30] = 0.0;
   out_1190112393283239584[31] = 0.0;
   out_1190112393283239584[32] = 0.0;
   out_1190112393283239584[33] = 0.0;
   out_1190112393283239584[34] = 0.0;
   out_1190112393283239584[35] = 0.0;
   out_1190112393283239584[36] = 0.0;
   out_1190112393283239584[37] = 0.0;
   out_1190112393283239584[38] = 1.0;
   out_1190112393283239584[39] = 0.0;
   out_1190112393283239584[40] = 0.0;
   out_1190112393283239584[41] = 0.0;
   out_1190112393283239584[42] = 0.0;
   out_1190112393283239584[43] = 0.0;
   out_1190112393283239584[44] = 0.0;
   out_1190112393283239584[45] = 0.0;
   out_1190112393283239584[46] = 0.0;
   out_1190112393283239584[47] = 0.0;
   out_1190112393283239584[48] = 0.0;
   out_1190112393283239584[49] = 0.0;
   out_1190112393283239584[50] = 0.0;
   out_1190112393283239584[51] = 0.0;
   out_1190112393283239584[52] = 0.0;
   out_1190112393283239584[53] = 0.0;
   out_1190112393283239584[54] = 0.0;
   out_1190112393283239584[55] = 0.0;
   out_1190112393283239584[56] = 0.0;
   out_1190112393283239584[57] = 1.0;
   out_1190112393283239584[58] = 0.0;
   out_1190112393283239584[59] = 0.0;
   out_1190112393283239584[60] = 0.0;
   out_1190112393283239584[61] = 0.0;
   out_1190112393283239584[62] = 0.0;
   out_1190112393283239584[63] = 0.0;
   out_1190112393283239584[64] = 0.0;
   out_1190112393283239584[65] = 0.0;
   out_1190112393283239584[66] = 0.0;
   out_1190112393283239584[67] = 0.0;
   out_1190112393283239584[68] = 0.0;
   out_1190112393283239584[69] = 0.0;
   out_1190112393283239584[70] = 0.0;
   out_1190112393283239584[71] = 0.0;
   out_1190112393283239584[72] = 0.0;
   out_1190112393283239584[73] = 0.0;
   out_1190112393283239584[74] = 0.0;
   out_1190112393283239584[75] = 0.0;
   out_1190112393283239584[76] = 1.0;
   out_1190112393283239584[77] = 0.0;
   out_1190112393283239584[78] = 0.0;
   out_1190112393283239584[79] = 0.0;
   out_1190112393283239584[80] = 0.0;
   out_1190112393283239584[81] = 0.0;
   out_1190112393283239584[82] = 0.0;
   out_1190112393283239584[83] = 0.0;
   out_1190112393283239584[84] = 0.0;
   out_1190112393283239584[85] = 0.0;
   out_1190112393283239584[86] = 0.0;
   out_1190112393283239584[87] = 0.0;
   out_1190112393283239584[88] = 0.0;
   out_1190112393283239584[89] = 0.0;
   out_1190112393283239584[90] = 0.0;
   out_1190112393283239584[91] = 0.0;
   out_1190112393283239584[92] = 0.0;
   out_1190112393283239584[93] = 0.0;
   out_1190112393283239584[94] = 0.0;
   out_1190112393283239584[95] = 1.0;
   out_1190112393283239584[96] = 0.0;
   out_1190112393283239584[97] = 0.0;
   out_1190112393283239584[98] = 0.0;
   out_1190112393283239584[99] = 0.0;
   out_1190112393283239584[100] = 0.0;
   out_1190112393283239584[101] = 0.0;
   out_1190112393283239584[102] = 0.0;
   out_1190112393283239584[103] = 0.0;
   out_1190112393283239584[104] = 0.0;
   out_1190112393283239584[105] = 0.0;
   out_1190112393283239584[106] = 0.0;
   out_1190112393283239584[107] = 0.0;
   out_1190112393283239584[108] = 0.0;
   out_1190112393283239584[109] = 0.0;
   out_1190112393283239584[110] = 0.0;
   out_1190112393283239584[111] = 0.0;
   out_1190112393283239584[112] = 0.0;
   out_1190112393283239584[113] = 0.0;
   out_1190112393283239584[114] = 1.0;
   out_1190112393283239584[115] = 0.0;
   out_1190112393283239584[116] = 0.0;
   out_1190112393283239584[117] = 0.0;
   out_1190112393283239584[118] = 0.0;
   out_1190112393283239584[119] = 0.0;
   out_1190112393283239584[120] = 0.0;
   out_1190112393283239584[121] = 0.0;
   out_1190112393283239584[122] = 0.0;
   out_1190112393283239584[123] = 0.0;
   out_1190112393283239584[124] = 0.0;
   out_1190112393283239584[125] = 0.0;
   out_1190112393283239584[126] = 0.0;
   out_1190112393283239584[127] = 0.0;
   out_1190112393283239584[128] = 0.0;
   out_1190112393283239584[129] = 0.0;
   out_1190112393283239584[130] = 0.0;
   out_1190112393283239584[131] = 0.0;
   out_1190112393283239584[132] = 0.0;
   out_1190112393283239584[133] = 1.0;
   out_1190112393283239584[134] = 0.0;
   out_1190112393283239584[135] = 0.0;
   out_1190112393283239584[136] = 0.0;
   out_1190112393283239584[137] = 0.0;
   out_1190112393283239584[138] = 0.0;
   out_1190112393283239584[139] = 0.0;
   out_1190112393283239584[140] = 0.0;
   out_1190112393283239584[141] = 0.0;
   out_1190112393283239584[142] = 0.0;
   out_1190112393283239584[143] = 0.0;
   out_1190112393283239584[144] = 0.0;
   out_1190112393283239584[145] = 0.0;
   out_1190112393283239584[146] = 0.0;
   out_1190112393283239584[147] = 0.0;
   out_1190112393283239584[148] = 0.0;
   out_1190112393283239584[149] = 0.0;
   out_1190112393283239584[150] = 0.0;
   out_1190112393283239584[151] = 0.0;
   out_1190112393283239584[152] = 1.0;
   out_1190112393283239584[153] = 0.0;
   out_1190112393283239584[154] = 0.0;
   out_1190112393283239584[155] = 0.0;
   out_1190112393283239584[156] = 0.0;
   out_1190112393283239584[157] = 0.0;
   out_1190112393283239584[158] = 0.0;
   out_1190112393283239584[159] = 0.0;
   out_1190112393283239584[160] = 0.0;
   out_1190112393283239584[161] = 0.0;
   out_1190112393283239584[162] = 0.0;
   out_1190112393283239584[163] = 0.0;
   out_1190112393283239584[164] = 0.0;
   out_1190112393283239584[165] = 0.0;
   out_1190112393283239584[166] = 0.0;
   out_1190112393283239584[167] = 0.0;
   out_1190112393283239584[168] = 0.0;
   out_1190112393283239584[169] = 0.0;
   out_1190112393283239584[170] = 0.0;
   out_1190112393283239584[171] = 1.0;
   out_1190112393283239584[172] = 0.0;
   out_1190112393283239584[173] = 0.0;
   out_1190112393283239584[174] = 0.0;
   out_1190112393283239584[175] = 0.0;
   out_1190112393283239584[176] = 0.0;
   out_1190112393283239584[177] = 0.0;
   out_1190112393283239584[178] = 0.0;
   out_1190112393283239584[179] = 0.0;
   out_1190112393283239584[180] = 0.0;
   out_1190112393283239584[181] = 0.0;
   out_1190112393283239584[182] = 0.0;
   out_1190112393283239584[183] = 0.0;
   out_1190112393283239584[184] = 0.0;
   out_1190112393283239584[185] = 0.0;
   out_1190112393283239584[186] = 0.0;
   out_1190112393283239584[187] = 0.0;
   out_1190112393283239584[188] = 0.0;
   out_1190112393283239584[189] = 0.0;
   out_1190112393283239584[190] = 1.0;
   out_1190112393283239584[191] = 0.0;
   out_1190112393283239584[192] = 0.0;
   out_1190112393283239584[193] = 0.0;
   out_1190112393283239584[194] = 0.0;
   out_1190112393283239584[195] = 0.0;
   out_1190112393283239584[196] = 0.0;
   out_1190112393283239584[197] = 0.0;
   out_1190112393283239584[198] = 0.0;
   out_1190112393283239584[199] = 0.0;
   out_1190112393283239584[200] = 0.0;
   out_1190112393283239584[201] = 0.0;
   out_1190112393283239584[202] = 0.0;
   out_1190112393283239584[203] = 0.0;
   out_1190112393283239584[204] = 0.0;
   out_1190112393283239584[205] = 0.0;
   out_1190112393283239584[206] = 0.0;
   out_1190112393283239584[207] = 0.0;
   out_1190112393283239584[208] = 0.0;
   out_1190112393283239584[209] = 1.0;
   out_1190112393283239584[210] = 0.0;
   out_1190112393283239584[211] = 0.0;
   out_1190112393283239584[212] = 0.0;
   out_1190112393283239584[213] = 0.0;
   out_1190112393283239584[214] = 0.0;
   out_1190112393283239584[215] = 0.0;
   out_1190112393283239584[216] = 0.0;
   out_1190112393283239584[217] = 0.0;
   out_1190112393283239584[218] = 0.0;
   out_1190112393283239584[219] = 0.0;
   out_1190112393283239584[220] = 0.0;
   out_1190112393283239584[221] = 0.0;
   out_1190112393283239584[222] = 0.0;
   out_1190112393283239584[223] = 0.0;
   out_1190112393283239584[224] = 0.0;
   out_1190112393283239584[225] = 0.0;
   out_1190112393283239584[226] = 0.0;
   out_1190112393283239584[227] = 0.0;
   out_1190112393283239584[228] = 1.0;
   out_1190112393283239584[229] = 0.0;
   out_1190112393283239584[230] = 0.0;
   out_1190112393283239584[231] = 0.0;
   out_1190112393283239584[232] = 0.0;
   out_1190112393283239584[233] = 0.0;
   out_1190112393283239584[234] = 0.0;
   out_1190112393283239584[235] = 0.0;
   out_1190112393283239584[236] = 0.0;
   out_1190112393283239584[237] = 0.0;
   out_1190112393283239584[238] = 0.0;
   out_1190112393283239584[239] = 0.0;
   out_1190112393283239584[240] = 0.0;
   out_1190112393283239584[241] = 0.0;
   out_1190112393283239584[242] = 0.0;
   out_1190112393283239584[243] = 0.0;
   out_1190112393283239584[244] = 0.0;
   out_1190112393283239584[245] = 0.0;
   out_1190112393283239584[246] = 0.0;
   out_1190112393283239584[247] = 1.0;
   out_1190112393283239584[248] = 0.0;
   out_1190112393283239584[249] = 0.0;
   out_1190112393283239584[250] = 0.0;
   out_1190112393283239584[251] = 0.0;
   out_1190112393283239584[252] = 0.0;
   out_1190112393283239584[253] = 0.0;
   out_1190112393283239584[254] = 0.0;
   out_1190112393283239584[255] = 0.0;
   out_1190112393283239584[256] = 0.0;
   out_1190112393283239584[257] = 0.0;
   out_1190112393283239584[258] = 0.0;
   out_1190112393283239584[259] = 0.0;
   out_1190112393283239584[260] = 0.0;
   out_1190112393283239584[261] = 0.0;
   out_1190112393283239584[262] = 0.0;
   out_1190112393283239584[263] = 0.0;
   out_1190112393283239584[264] = 0.0;
   out_1190112393283239584[265] = 0.0;
   out_1190112393283239584[266] = 1.0;
   out_1190112393283239584[267] = 0.0;
   out_1190112393283239584[268] = 0.0;
   out_1190112393283239584[269] = 0.0;
   out_1190112393283239584[270] = 0.0;
   out_1190112393283239584[271] = 0.0;
   out_1190112393283239584[272] = 0.0;
   out_1190112393283239584[273] = 0.0;
   out_1190112393283239584[274] = 0.0;
   out_1190112393283239584[275] = 0.0;
   out_1190112393283239584[276] = 0.0;
   out_1190112393283239584[277] = 0.0;
   out_1190112393283239584[278] = 0.0;
   out_1190112393283239584[279] = 0.0;
   out_1190112393283239584[280] = 0.0;
   out_1190112393283239584[281] = 0.0;
   out_1190112393283239584[282] = 0.0;
   out_1190112393283239584[283] = 0.0;
   out_1190112393283239584[284] = 0.0;
   out_1190112393283239584[285] = 1.0;
   out_1190112393283239584[286] = 0.0;
   out_1190112393283239584[287] = 0.0;
   out_1190112393283239584[288] = 0.0;
   out_1190112393283239584[289] = 0.0;
   out_1190112393283239584[290] = 0.0;
   out_1190112393283239584[291] = 0.0;
   out_1190112393283239584[292] = 0.0;
   out_1190112393283239584[293] = 0.0;
   out_1190112393283239584[294] = 0.0;
   out_1190112393283239584[295] = 0.0;
   out_1190112393283239584[296] = 0.0;
   out_1190112393283239584[297] = 0.0;
   out_1190112393283239584[298] = 0.0;
   out_1190112393283239584[299] = 0.0;
   out_1190112393283239584[300] = 0.0;
   out_1190112393283239584[301] = 0.0;
   out_1190112393283239584[302] = 0.0;
   out_1190112393283239584[303] = 0.0;
   out_1190112393283239584[304] = 1.0;
   out_1190112393283239584[305] = 0.0;
   out_1190112393283239584[306] = 0.0;
   out_1190112393283239584[307] = 0.0;
   out_1190112393283239584[308] = 0.0;
   out_1190112393283239584[309] = 0.0;
   out_1190112393283239584[310] = 0.0;
   out_1190112393283239584[311] = 0.0;
   out_1190112393283239584[312] = 0.0;
   out_1190112393283239584[313] = 0.0;
   out_1190112393283239584[314] = 0.0;
   out_1190112393283239584[315] = 0.0;
   out_1190112393283239584[316] = 0.0;
   out_1190112393283239584[317] = 0.0;
   out_1190112393283239584[318] = 0.0;
   out_1190112393283239584[319] = 0.0;
   out_1190112393283239584[320] = 0.0;
   out_1190112393283239584[321] = 0.0;
   out_1190112393283239584[322] = 0.0;
   out_1190112393283239584[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_9168494713704045021) {
   out_9168494713704045021[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_9168494713704045021[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_9168494713704045021[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_9168494713704045021[3] = dt*state[12] + state[3];
   out_9168494713704045021[4] = dt*state[13] + state[4];
   out_9168494713704045021[5] = dt*state[14] + state[5];
   out_9168494713704045021[6] = state[6];
   out_9168494713704045021[7] = state[7];
   out_9168494713704045021[8] = state[8];
   out_9168494713704045021[9] = state[9];
   out_9168494713704045021[10] = state[10];
   out_9168494713704045021[11] = state[11];
   out_9168494713704045021[12] = state[12];
   out_9168494713704045021[13] = state[13];
   out_9168494713704045021[14] = state[14];
   out_9168494713704045021[15] = state[15];
   out_9168494713704045021[16] = state[16];
   out_9168494713704045021[17] = state[17];
}
void F_fun(double *state, double dt, double *out_1121224980192808438) {
   out_1121224980192808438[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1121224980192808438[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1121224980192808438[2] = 0;
   out_1121224980192808438[3] = 0;
   out_1121224980192808438[4] = 0;
   out_1121224980192808438[5] = 0;
   out_1121224980192808438[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1121224980192808438[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1121224980192808438[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1121224980192808438[9] = 0;
   out_1121224980192808438[10] = 0;
   out_1121224980192808438[11] = 0;
   out_1121224980192808438[12] = 0;
   out_1121224980192808438[13] = 0;
   out_1121224980192808438[14] = 0;
   out_1121224980192808438[15] = 0;
   out_1121224980192808438[16] = 0;
   out_1121224980192808438[17] = 0;
   out_1121224980192808438[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1121224980192808438[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1121224980192808438[20] = 0;
   out_1121224980192808438[21] = 0;
   out_1121224980192808438[22] = 0;
   out_1121224980192808438[23] = 0;
   out_1121224980192808438[24] = 0;
   out_1121224980192808438[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1121224980192808438[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1121224980192808438[27] = 0;
   out_1121224980192808438[28] = 0;
   out_1121224980192808438[29] = 0;
   out_1121224980192808438[30] = 0;
   out_1121224980192808438[31] = 0;
   out_1121224980192808438[32] = 0;
   out_1121224980192808438[33] = 0;
   out_1121224980192808438[34] = 0;
   out_1121224980192808438[35] = 0;
   out_1121224980192808438[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1121224980192808438[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1121224980192808438[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1121224980192808438[39] = 0;
   out_1121224980192808438[40] = 0;
   out_1121224980192808438[41] = 0;
   out_1121224980192808438[42] = 0;
   out_1121224980192808438[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1121224980192808438[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1121224980192808438[45] = 0;
   out_1121224980192808438[46] = 0;
   out_1121224980192808438[47] = 0;
   out_1121224980192808438[48] = 0;
   out_1121224980192808438[49] = 0;
   out_1121224980192808438[50] = 0;
   out_1121224980192808438[51] = 0;
   out_1121224980192808438[52] = 0;
   out_1121224980192808438[53] = 0;
   out_1121224980192808438[54] = 0;
   out_1121224980192808438[55] = 0;
   out_1121224980192808438[56] = 0;
   out_1121224980192808438[57] = 1;
   out_1121224980192808438[58] = 0;
   out_1121224980192808438[59] = 0;
   out_1121224980192808438[60] = 0;
   out_1121224980192808438[61] = 0;
   out_1121224980192808438[62] = 0;
   out_1121224980192808438[63] = 0;
   out_1121224980192808438[64] = 0;
   out_1121224980192808438[65] = 0;
   out_1121224980192808438[66] = dt;
   out_1121224980192808438[67] = 0;
   out_1121224980192808438[68] = 0;
   out_1121224980192808438[69] = 0;
   out_1121224980192808438[70] = 0;
   out_1121224980192808438[71] = 0;
   out_1121224980192808438[72] = 0;
   out_1121224980192808438[73] = 0;
   out_1121224980192808438[74] = 0;
   out_1121224980192808438[75] = 0;
   out_1121224980192808438[76] = 1;
   out_1121224980192808438[77] = 0;
   out_1121224980192808438[78] = 0;
   out_1121224980192808438[79] = 0;
   out_1121224980192808438[80] = 0;
   out_1121224980192808438[81] = 0;
   out_1121224980192808438[82] = 0;
   out_1121224980192808438[83] = 0;
   out_1121224980192808438[84] = 0;
   out_1121224980192808438[85] = dt;
   out_1121224980192808438[86] = 0;
   out_1121224980192808438[87] = 0;
   out_1121224980192808438[88] = 0;
   out_1121224980192808438[89] = 0;
   out_1121224980192808438[90] = 0;
   out_1121224980192808438[91] = 0;
   out_1121224980192808438[92] = 0;
   out_1121224980192808438[93] = 0;
   out_1121224980192808438[94] = 0;
   out_1121224980192808438[95] = 1;
   out_1121224980192808438[96] = 0;
   out_1121224980192808438[97] = 0;
   out_1121224980192808438[98] = 0;
   out_1121224980192808438[99] = 0;
   out_1121224980192808438[100] = 0;
   out_1121224980192808438[101] = 0;
   out_1121224980192808438[102] = 0;
   out_1121224980192808438[103] = 0;
   out_1121224980192808438[104] = dt;
   out_1121224980192808438[105] = 0;
   out_1121224980192808438[106] = 0;
   out_1121224980192808438[107] = 0;
   out_1121224980192808438[108] = 0;
   out_1121224980192808438[109] = 0;
   out_1121224980192808438[110] = 0;
   out_1121224980192808438[111] = 0;
   out_1121224980192808438[112] = 0;
   out_1121224980192808438[113] = 0;
   out_1121224980192808438[114] = 1;
   out_1121224980192808438[115] = 0;
   out_1121224980192808438[116] = 0;
   out_1121224980192808438[117] = 0;
   out_1121224980192808438[118] = 0;
   out_1121224980192808438[119] = 0;
   out_1121224980192808438[120] = 0;
   out_1121224980192808438[121] = 0;
   out_1121224980192808438[122] = 0;
   out_1121224980192808438[123] = 0;
   out_1121224980192808438[124] = 0;
   out_1121224980192808438[125] = 0;
   out_1121224980192808438[126] = 0;
   out_1121224980192808438[127] = 0;
   out_1121224980192808438[128] = 0;
   out_1121224980192808438[129] = 0;
   out_1121224980192808438[130] = 0;
   out_1121224980192808438[131] = 0;
   out_1121224980192808438[132] = 0;
   out_1121224980192808438[133] = 1;
   out_1121224980192808438[134] = 0;
   out_1121224980192808438[135] = 0;
   out_1121224980192808438[136] = 0;
   out_1121224980192808438[137] = 0;
   out_1121224980192808438[138] = 0;
   out_1121224980192808438[139] = 0;
   out_1121224980192808438[140] = 0;
   out_1121224980192808438[141] = 0;
   out_1121224980192808438[142] = 0;
   out_1121224980192808438[143] = 0;
   out_1121224980192808438[144] = 0;
   out_1121224980192808438[145] = 0;
   out_1121224980192808438[146] = 0;
   out_1121224980192808438[147] = 0;
   out_1121224980192808438[148] = 0;
   out_1121224980192808438[149] = 0;
   out_1121224980192808438[150] = 0;
   out_1121224980192808438[151] = 0;
   out_1121224980192808438[152] = 1;
   out_1121224980192808438[153] = 0;
   out_1121224980192808438[154] = 0;
   out_1121224980192808438[155] = 0;
   out_1121224980192808438[156] = 0;
   out_1121224980192808438[157] = 0;
   out_1121224980192808438[158] = 0;
   out_1121224980192808438[159] = 0;
   out_1121224980192808438[160] = 0;
   out_1121224980192808438[161] = 0;
   out_1121224980192808438[162] = 0;
   out_1121224980192808438[163] = 0;
   out_1121224980192808438[164] = 0;
   out_1121224980192808438[165] = 0;
   out_1121224980192808438[166] = 0;
   out_1121224980192808438[167] = 0;
   out_1121224980192808438[168] = 0;
   out_1121224980192808438[169] = 0;
   out_1121224980192808438[170] = 0;
   out_1121224980192808438[171] = 1;
   out_1121224980192808438[172] = 0;
   out_1121224980192808438[173] = 0;
   out_1121224980192808438[174] = 0;
   out_1121224980192808438[175] = 0;
   out_1121224980192808438[176] = 0;
   out_1121224980192808438[177] = 0;
   out_1121224980192808438[178] = 0;
   out_1121224980192808438[179] = 0;
   out_1121224980192808438[180] = 0;
   out_1121224980192808438[181] = 0;
   out_1121224980192808438[182] = 0;
   out_1121224980192808438[183] = 0;
   out_1121224980192808438[184] = 0;
   out_1121224980192808438[185] = 0;
   out_1121224980192808438[186] = 0;
   out_1121224980192808438[187] = 0;
   out_1121224980192808438[188] = 0;
   out_1121224980192808438[189] = 0;
   out_1121224980192808438[190] = 1;
   out_1121224980192808438[191] = 0;
   out_1121224980192808438[192] = 0;
   out_1121224980192808438[193] = 0;
   out_1121224980192808438[194] = 0;
   out_1121224980192808438[195] = 0;
   out_1121224980192808438[196] = 0;
   out_1121224980192808438[197] = 0;
   out_1121224980192808438[198] = 0;
   out_1121224980192808438[199] = 0;
   out_1121224980192808438[200] = 0;
   out_1121224980192808438[201] = 0;
   out_1121224980192808438[202] = 0;
   out_1121224980192808438[203] = 0;
   out_1121224980192808438[204] = 0;
   out_1121224980192808438[205] = 0;
   out_1121224980192808438[206] = 0;
   out_1121224980192808438[207] = 0;
   out_1121224980192808438[208] = 0;
   out_1121224980192808438[209] = 1;
   out_1121224980192808438[210] = 0;
   out_1121224980192808438[211] = 0;
   out_1121224980192808438[212] = 0;
   out_1121224980192808438[213] = 0;
   out_1121224980192808438[214] = 0;
   out_1121224980192808438[215] = 0;
   out_1121224980192808438[216] = 0;
   out_1121224980192808438[217] = 0;
   out_1121224980192808438[218] = 0;
   out_1121224980192808438[219] = 0;
   out_1121224980192808438[220] = 0;
   out_1121224980192808438[221] = 0;
   out_1121224980192808438[222] = 0;
   out_1121224980192808438[223] = 0;
   out_1121224980192808438[224] = 0;
   out_1121224980192808438[225] = 0;
   out_1121224980192808438[226] = 0;
   out_1121224980192808438[227] = 0;
   out_1121224980192808438[228] = 1;
   out_1121224980192808438[229] = 0;
   out_1121224980192808438[230] = 0;
   out_1121224980192808438[231] = 0;
   out_1121224980192808438[232] = 0;
   out_1121224980192808438[233] = 0;
   out_1121224980192808438[234] = 0;
   out_1121224980192808438[235] = 0;
   out_1121224980192808438[236] = 0;
   out_1121224980192808438[237] = 0;
   out_1121224980192808438[238] = 0;
   out_1121224980192808438[239] = 0;
   out_1121224980192808438[240] = 0;
   out_1121224980192808438[241] = 0;
   out_1121224980192808438[242] = 0;
   out_1121224980192808438[243] = 0;
   out_1121224980192808438[244] = 0;
   out_1121224980192808438[245] = 0;
   out_1121224980192808438[246] = 0;
   out_1121224980192808438[247] = 1;
   out_1121224980192808438[248] = 0;
   out_1121224980192808438[249] = 0;
   out_1121224980192808438[250] = 0;
   out_1121224980192808438[251] = 0;
   out_1121224980192808438[252] = 0;
   out_1121224980192808438[253] = 0;
   out_1121224980192808438[254] = 0;
   out_1121224980192808438[255] = 0;
   out_1121224980192808438[256] = 0;
   out_1121224980192808438[257] = 0;
   out_1121224980192808438[258] = 0;
   out_1121224980192808438[259] = 0;
   out_1121224980192808438[260] = 0;
   out_1121224980192808438[261] = 0;
   out_1121224980192808438[262] = 0;
   out_1121224980192808438[263] = 0;
   out_1121224980192808438[264] = 0;
   out_1121224980192808438[265] = 0;
   out_1121224980192808438[266] = 1;
   out_1121224980192808438[267] = 0;
   out_1121224980192808438[268] = 0;
   out_1121224980192808438[269] = 0;
   out_1121224980192808438[270] = 0;
   out_1121224980192808438[271] = 0;
   out_1121224980192808438[272] = 0;
   out_1121224980192808438[273] = 0;
   out_1121224980192808438[274] = 0;
   out_1121224980192808438[275] = 0;
   out_1121224980192808438[276] = 0;
   out_1121224980192808438[277] = 0;
   out_1121224980192808438[278] = 0;
   out_1121224980192808438[279] = 0;
   out_1121224980192808438[280] = 0;
   out_1121224980192808438[281] = 0;
   out_1121224980192808438[282] = 0;
   out_1121224980192808438[283] = 0;
   out_1121224980192808438[284] = 0;
   out_1121224980192808438[285] = 1;
   out_1121224980192808438[286] = 0;
   out_1121224980192808438[287] = 0;
   out_1121224980192808438[288] = 0;
   out_1121224980192808438[289] = 0;
   out_1121224980192808438[290] = 0;
   out_1121224980192808438[291] = 0;
   out_1121224980192808438[292] = 0;
   out_1121224980192808438[293] = 0;
   out_1121224980192808438[294] = 0;
   out_1121224980192808438[295] = 0;
   out_1121224980192808438[296] = 0;
   out_1121224980192808438[297] = 0;
   out_1121224980192808438[298] = 0;
   out_1121224980192808438[299] = 0;
   out_1121224980192808438[300] = 0;
   out_1121224980192808438[301] = 0;
   out_1121224980192808438[302] = 0;
   out_1121224980192808438[303] = 0;
   out_1121224980192808438[304] = 1;
   out_1121224980192808438[305] = 0;
   out_1121224980192808438[306] = 0;
   out_1121224980192808438[307] = 0;
   out_1121224980192808438[308] = 0;
   out_1121224980192808438[309] = 0;
   out_1121224980192808438[310] = 0;
   out_1121224980192808438[311] = 0;
   out_1121224980192808438[312] = 0;
   out_1121224980192808438[313] = 0;
   out_1121224980192808438[314] = 0;
   out_1121224980192808438[315] = 0;
   out_1121224980192808438[316] = 0;
   out_1121224980192808438[317] = 0;
   out_1121224980192808438[318] = 0;
   out_1121224980192808438[319] = 0;
   out_1121224980192808438[320] = 0;
   out_1121224980192808438[321] = 0;
   out_1121224980192808438[322] = 0;
   out_1121224980192808438[323] = 1;
}
void h_4(double *state, double *unused, double *out_8525161893391172423) {
   out_8525161893391172423[0] = state[6] + state[9];
   out_8525161893391172423[1] = state[7] + state[10];
   out_8525161893391172423[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_7754249272774581758) {
   out_7754249272774581758[0] = 0;
   out_7754249272774581758[1] = 0;
   out_7754249272774581758[2] = 0;
   out_7754249272774581758[3] = 0;
   out_7754249272774581758[4] = 0;
   out_7754249272774581758[5] = 0;
   out_7754249272774581758[6] = 1;
   out_7754249272774581758[7] = 0;
   out_7754249272774581758[8] = 0;
   out_7754249272774581758[9] = 1;
   out_7754249272774581758[10] = 0;
   out_7754249272774581758[11] = 0;
   out_7754249272774581758[12] = 0;
   out_7754249272774581758[13] = 0;
   out_7754249272774581758[14] = 0;
   out_7754249272774581758[15] = 0;
   out_7754249272774581758[16] = 0;
   out_7754249272774581758[17] = 0;
   out_7754249272774581758[18] = 0;
   out_7754249272774581758[19] = 0;
   out_7754249272774581758[20] = 0;
   out_7754249272774581758[21] = 0;
   out_7754249272774581758[22] = 0;
   out_7754249272774581758[23] = 0;
   out_7754249272774581758[24] = 0;
   out_7754249272774581758[25] = 1;
   out_7754249272774581758[26] = 0;
   out_7754249272774581758[27] = 0;
   out_7754249272774581758[28] = 1;
   out_7754249272774581758[29] = 0;
   out_7754249272774581758[30] = 0;
   out_7754249272774581758[31] = 0;
   out_7754249272774581758[32] = 0;
   out_7754249272774581758[33] = 0;
   out_7754249272774581758[34] = 0;
   out_7754249272774581758[35] = 0;
   out_7754249272774581758[36] = 0;
   out_7754249272774581758[37] = 0;
   out_7754249272774581758[38] = 0;
   out_7754249272774581758[39] = 0;
   out_7754249272774581758[40] = 0;
   out_7754249272774581758[41] = 0;
   out_7754249272774581758[42] = 0;
   out_7754249272774581758[43] = 0;
   out_7754249272774581758[44] = 1;
   out_7754249272774581758[45] = 0;
   out_7754249272774581758[46] = 0;
   out_7754249272774581758[47] = 1;
   out_7754249272774581758[48] = 0;
   out_7754249272774581758[49] = 0;
   out_7754249272774581758[50] = 0;
   out_7754249272774581758[51] = 0;
   out_7754249272774581758[52] = 0;
   out_7754249272774581758[53] = 0;
}
void h_10(double *state, double *unused, double *out_510609263223879456) {
   out_510609263223879456[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_510609263223879456[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_510609263223879456[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_2605187161796240560) {
   out_2605187161796240560[0] = 0;
   out_2605187161796240560[1] = 9.8100000000000005*cos(state[1]);
   out_2605187161796240560[2] = 0;
   out_2605187161796240560[3] = 0;
   out_2605187161796240560[4] = -state[8];
   out_2605187161796240560[5] = state[7];
   out_2605187161796240560[6] = 0;
   out_2605187161796240560[7] = state[5];
   out_2605187161796240560[8] = -state[4];
   out_2605187161796240560[9] = 0;
   out_2605187161796240560[10] = 0;
   out_2605187161796240560[11] = 0;
   out_2605187161796240560[12] = 1;
   out_2605187161796240560[13] = 0;
   out_2605187161796240560[14] = 0;
   out_2605187161796240560[15] = 1;
   out_2605187161796240560[16] = 0;
   out_2605187161796240560[17] = 0;
   out_2605187161796240560[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_2605187161796240560[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_2605187161796240560[20] = 0;
   out_2605187161796240560[21] = state[8];
   out_2605187161796240560[22] = 0;
   out_2605187161796240560[23] = -state[6];
   out_2605187161796240560[24] = -state[5];
   out_2605187161796240560[25] = 0;
   out_2605187161796240560[26] = state[3];
   out_2605187161796240560[27] = 0;
   out_2605187161796240560[28] = 0;
   out_2605187161796240560[29] = 0;
   out_2605187161796240560[30] = 0;
   out_2605187161796240560[31] = 1;
   out_2605187161796240560[32] = 0;
   out_2605187161796240560[33] = 0;
   out_2605187161796240560[34] = 1;
   out_2605187161796240560[35] = 0;
   out_2605187161796240560[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_2605187161796240560[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_2605187161796240560[38] = 0;
   out_2605187161796240560[39] = -state[7];
   out_2605187161796240560[40] = state[6];
   out_2605187161796240560[41] = 0;
   out_2605187161796240560[42] = state[4];
   out_2605187161796240560[43] = -state[3];
   out_2605187161796240560[44] = 0;
   out_2605187161796240560[45] = 0;
   out_2605187161796240560[46] = 0;
   out_2605187161796240560[47] = 0;
   out_2605187161796240560[48] = 0;
   out_2605187161796240560[49] = 0;
   out_2605187161796240560[50] = 1;
   out_2605187161796240560[51] = 0;
   out_2605187161796240560[52] = 0;
   out_2605187161796240560[53] = 1;
}
void h_13(double *state, double *unused, double *out_7123922515192424829) {
   out_7123922515192424829[0] = state[3];
   out_7123922515192424829[1] = state[4];
   out_7123922515192424829[2] = state[5];
}
void H_13(double *state, double *unused, double *out_4541975447442248957) {
   out_4541975447442248957[0] = 0;
   out_4541975447442248957[1] = 0;
   out_4541975447442248957[2] = 0;
   out_4541975447442248957[3] = 1;
   out_4541975447442248957[4] = 0;
   out_4541975447442248957[5] = 0;
   out_4541975447442248957[6] = 0;
   out_4541975447442248957[7] = 0;
   out_4541975447442248957[8] = 0;
   out_4541975447442248957[9] = 0;
   out_4541975447442248957[10] = 0;
   out_4541975447442248957[11] = 0;
   out_4541975447442248957[12] = 0;
   out_4541975447442248957[13] = 0;
   out_4541975447442248957[14] = 0;
   out_4541975447442248957[15] = 0;
   out_4541975447442248957[16] = 0;
   out_4541975447442248957[17] = 0;
   out_4541975447442248957[18] = 0;
   out_4541975447442248957[19] = 0;
   out_4541975447442248957[20] = 0;
   out_4541975447442248957[21] = 0;
   out_4541975447442248957[22] = 1;
   out_4541975447442248957[23] = 0;
   out_4541975447442248957[24] = 0;
   out_4541975447442248957[25] = 0;
   out_4541975447442248957[26] = 0;
   out_4541975447442248957[27] = 0;
   out_4541975447442248957[28] = 0;
   out_4541975447442248957[29] = 0;
   out_4541975447442248957[30] = 0;
   out_4541975447442248957[31] = 0;
   out_4541975447442248957[32] = 0;
   out_4541975447442248957[33] = 0;
   out_4541975447442248957[34] = 0;
   out_4541975447442248957[35] = 0;
   out_4541975447442248957[36] = 0;
   out_4541975447442248957[37] = 0;
   out_4541975447442248957[38] = 0;
   out_4541975447442248957[39] = 0;
   out_4541975447442248957[40] = 0;
   out_4541975447442248957[41] = 1;
   out_4541975447442248957[42] = 0;
   out_4541975447442248957[43] = 0;
   out_4541975447442248957[44] = 0;
   out_4541975447442248957[45] = 0;
   out_4541975447442248957[46] = 0;
   out_4541975447442248957[47] = 0;
   out_4541975447442248957[48] = 0;
   out_4541975447442248957[49] = 0;
   out_4541975447442248957[50] = 0;
   out_4541975447442248957[51] = 0;
   out_4541975447442248957[52] = 0;
   out_4541975447442248957[53] = 0;
}
void h_14(double *state, double *unused, double *out_8334399274337482245) {
   out_8334399274337482245[0] = state[6];
   out_8334399274337482245[1] = state[7];
   out_8334399274337482245[2] = state[8];
}
void H_14(double *state, double *unused, double *out_7609706368639597562) {
   out_7609706368639597562[0] = 0;
   out_7609706368639597562[1] = 0;
   out_7609706368639597562[2] = 0;
   out_7609706368639597562[3] = 0;
   out_7609706368639597562[4] = 0;
   out_7609706368639597562[5] = 0;
   out_7609706368639597562[6] = 1;
   out_7609706368639597562[7] = 0;
   out_7609706368639597562[8] = 0;
   out_7609706368639597562[9] = 0;
   out_7609706368639597562[10] = 0;
   out_7609706368639597562[11] = 0;
   out_7609706368639597562[12] = 0;
   out_7609706368639597562[13] = 0;
   out_7609706368639597562[14] = 0;
   out_7609706368639597562[15] = 0;
   out_7609706368639597562[16] = 0;
   out_7609706368639597562[17] = 0;
   out_7609706368639597562[18] = 0;
   out_7609706368639597562[19] = 0;
   out_7609706368639597562[20] = 0;
   out_7609706368639597562[21] = 0;
   out_7609706368639597562[22] = 0;
   out_7609706368639597562[23] = 0;
   out_7609706368639597562[24] = 0;
   out_7609706368639597562[25] = 1;
   out_7609706368639597562[26] = 0;
   out_7609706368639597562[27] = 0;
   out_7609706368639597562[28] = 0;
   out_7609706368639597562[29] = 0;
   out_7609706368639597562[30] = 0;
   out_7609706368639597562[31] = 0;
   out_7609706368639597562[32] = 0;
   out_7609706368639597562[33] = 0;
   out_7609706368639597562[34] = 0;
   out_7609706368639597562[35] = 0;
   out_7609706368639597562[36] = 0;
   out_7609706368639597562[37] = 0;
   out_7609706368639597562[38] = 0;
   out_7609706368639597562[39] = 0;
   out_7609706368639597562[40] = 0;
   out_7609706368639597562[41] = 0;
   out_7609706368639597562[42] = 0;
   out_7609706368639597562[43] = 0;
   out_7609706368639597562[44] = 1;
   out_7609706368639597562[45] = 0;
   out_7609706368639597562[46] = 0;
   out_7609706368639597562[47] = 0;
   out_7609706368639597562[48] = 0;
   out_7609706368639597562[49] = 0;
   out_7609706368639597562[50] = 0;
   out_7609706368639597562[51] = 0;
   out_7609706368639597562[52] = 0;
   out_7609706368639597562[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_3603141233841636008) {
  err_fun(nom_x, delta_x, out_3603141233841636008);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_3287067590044294547) {
  inv_err_fun(nom_x, true_x, out_3287067590044294547);
}
void pose_H_mod_fun(double *state, double *out_1190112393283239584) {
  H_mod_fun(state, out_1190112393283239584);
}
void pose_f_fun(double *state, double dt, double *out_9168494713704045021) {
  f_fun(state,  dt, out_9168494713704045021);
}
void pose_F_fun(double *state, double dt, double *out_1121224980192808438) {
  F_fun(state,  dt, out_1121224980192808438);
}
void pose_h_4(double *state, double *unused, double *out_8525161893391172423) {
  h_4(state, unused, out_8525161893391172423);
}
void pose_H_4(double *state, double *unused, double *out_7754249272774581758) {
  H_4(state, unused, out_7754249272774581758);
}
void pose_h_10(double *state, double *unused, double *out_510609263223879456) {
  h_10(state, unused, out_510609263223879456);
}
void pose_H_10(double *state, double *unused, double *out_2605187161796240560) {
  H_10(state, unused, out_2605187161796240560);
}
void pose_h_13(double *state, double *unused, double *out_7123922515192424829) {
  h_13(state, unused, out_7123922515192424829);
}
void pose_H_13(double *state, double *unused, double *out_4541975447442248957) {
  H_13(state, unused, out_4541975447442248957);
}
void pose_h_14(double *state, double *unused, double *out_8334399274337482245) {
  h_14(state, unused, out_8334399274337482245);
}
void pose_H_14(double *state, double *unused, double *out_7609706368639597562) {
  H_14(state, unused, out_7609706368639597562);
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
