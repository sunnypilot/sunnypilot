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
void err_fun(double *nom_x, double *delta_x, double *out_2801247145689855202) {
   out_2801247145689855202[0] = delta_x[0] + nom_x[0];
   out_2801247145689855202[1] = delta_x[1] + nom_x[1];
   out_2801247145689855202[2] = delta_x[2] + nom_x[2];
   out_2801247145689855202[3] = delta_x[3] + nom_x[3];
   out_2801247145689855202[4] = delta_x[4] + nom_x[4];
   out_2801247145689855202[5] = delta_x[5] + nom_x[5];
   out_2801247145689855202[6] = delta_x[6] + nom_x[6];
   out_2801247145689855202[7] = delta_x[7] + nom_x[7];
   out_2801247145689855202[8] = delta_x[8] + nom_x[8];
   out_2801247145689855202[9] = delta_x[9] + nom_x[9];
   out_2801247145689855202[10] = delta_x[10] + nom_x[10];
   out_2801247145689855202[11] = delta_x[11] + nom_x[11];
   out_2801247145689855202[12] = delta_x[12] + nom_x[12];
   out_2801247145689855202[13] = delta_x[13] + nom_x[13];
   out_2801247145689855202[14] = delta_x[14] + nom_x[14];
   out_2801247145689855202[15] = delta_x[15] + nom_x[15];
   out_2801247145689855202[16] = delta_x[16] + nom_x[16];
   out_2801247145689855202[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_8569396437409459699) {
   out_8569396437409459699[0] = -nom_x[0] + true_x[0];
   out_8569396437409459699[1] = -nom_x[1] + true_x[1];
   out_8569396437409459699[2] = -nom_x[2] + true_x[2];
   out_8569396437409459699[3] = -nom_x[3] + true_x[3];
   out_8569396437409459699[4] = -nom_x[4] + true_x[4];
   out_8569396437409459699[5] = -nom_x[5] + true_x[5];
   out_8569396437409459699[6] = -nom_x[6] + true_x[6];
   out_8569396437409459699[7] = -nom_x[7] + true_x[7];
   out_8569396437409459699[8] = -nom_x[8] + true_x[8];
   out_8569396437409459699[9] = -nom_x[9] + true_x[9];
   out_8569396437409459699[10] = -nom_x[10] + true_x[10];
   out_8569396437409459699[11] = -nom_x[11] + true_x[11];
   out_8569396437409459699[12] = -nom_x[12] + true_x[12];
   out_8569396437409459699[13] = -nom_x[13] + true_x[13];
   out_8569396437409459699[14] = -nom_x[14] + true_x[14];
   out_8569396437409459699[15] = -nom_x[15] + true_x[15];
   out_8569396437409459699[16] = -nom_x[16] + true_x[16];
   out_8569396437409459699[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_3175201544431517920) {
   out_3175201544431517920[0] = 1.0;
   out_3175201544431517920[1] = 0.0;
   out_3175201544431517920[2] = 0.0;
   out_3175201544431517920[3] = 0.0;
   out_3175201544431517920[4] = 0.0;
   out_3175201544431517920[5] = 0.0;
   out_3175201544431517920[6] = 0.0;
   out_3175201544431517920[7] = 0.0;
   out_3175201544431517920[8] = 0.0;
   out_3175201544431517920[9] = 0.0;
   out_3175201544431517920[10] = 0.0;
   out_3175201544431517920[11] = 0.0;
   out_3175201544431517920[12] = 0.0;
   out_3175201544431517920[13] = 0.0;
   out_3175201544431517920[14] = 0.0;
   out_3175201544431517920[15] = 0.0;
   out_3175201544431517920[16] = 0.0;
   out_3175201544431517920[17] = 0.0;
   out_3175201544431517920[18] = 0.0;
   out_3175201544431517920[19] = 1.0;
   out_3175201544431517920[20] = 0.0;
   out_3175201544431517920[21] = 0.0;
   out_3175201544431517920[22] = 0.0;
   out_3175201544431517920[23] = 0.0;
   out_3175201544431517920[24] = 0.0;
   out_3175201544431517920[25] = 0.0;
   out_3175201544431517920[26] = 0.0;
   out_3175201544431517920[27] = 0.0;
   out_3175201544431517920[28] = 0.0;
   out_3175201544431517920[29] = 0.0;
   out_3175201544431517920[30] = 0.0;
   out_3175201544431517920[31] = 0.0;
   out_3175201544431517920[32] = 0.0;
   out_3175201544431517920[33] = 0.0;
   out_3175201544431517920[34] = 0.0;
   out_3175201544431517920[35] = 0.0;
   out_3175201544431517920[36] = 0.0;
   out_3175201544431517920[37] = 0.0;
   out_3175201544431517920[38] = 1.0;
   out_3175201544431517920[39] = 0.0;
   out_3175201544431517920[40] = 0.0;
   out_3175201544431517920[41] = 0.0;
   out_3175201544431517920[42] = 0.0;
   out_3175201544431517920[43] = 0.0;
   out_3175201544431517920[44] = 0.0;
   out_3175201544431517920[45] = 0.0;
   out_3175201544431517920[46] = 0.0;
   out_3175201544431517920[47] = 0.0;
   out_3175201544431517920[48] = 0.0;
   out_3175201544431517920[49] = 0.0;
   out_3175201544431517920[50] = 0.0;
   out_3175201544431517920[51] = 0.0;
   out_3175201544431517920[52] = 0.0;
   out_3175201544431517920[53] = 0.0;
   out_3175201544431517920[54] = 0.0;
   out_3175201544431517920[55] = 0.0;
   out_3175201544431517920[56] = 0.0;
   out_3175201544431517920[57] = 1.0;
   out_3175201544431517920[58] = 0.0;
   out_3175201544431517920[59] = 0.0;
   out_3175201544431517920[60] = 0.0;
   out_3175201544431517920[61] = 0.0;
   out_3175201544431517920[62] = 0.0;
   out_3175201544431517920[63] = 0.0;
   out_3175201544431517920[64] = 0.0;
   out_3175201544431517920[65] = 0.0;
   out_3175201544431517920[66] = 0.0;
   out_3175201544431517920[67] = 0.0;
   out_3175201544431517920[68] = 0.0;
   out_3175201544431517920[69] = 0.0;
   out_3175201544431517920[70] = 0.0;
   out_3175201544431517920[71] = 0.0;
   out_3175201544431517920[72] = 0.0;
   out_3175201544431517920[73] = 0.0;
   out_3175201544431517920[74] = 0.0;
   out_3175201544431517920[75] = 0.0;
   out_3175201544431517920[76] = 1.0;
   out_3175201544431517920[77] = 0.0;
   out_3175201544431517920[78] = 0.0;
   out_3175201544431517920[79] = 0.0;
   out_3175201544431517920[80] = 0.0;
   out_3175201544431517920[81] = 0.0;
   out_3175201544431517920[82] = 0.0;
   out_3175201544431517920[83] = 0.0;
   out_3175201544431517920[84] = 0.0;
   out_3175201544431517920[85] = 0.0;
   out_3175201544431517920[86] = 0.0;
   out_3175201544431517920[87] = 0.0;
   out_3175201544431517920[88] = 0.0;
   out_3175201544431517920[89] = 0.0;
   out_3175201544431517920[90] = 0.0;
   out_3175201544431517920[91] = 0.0;
   out_3175201544431517920[92] = 0.0;
   out_3175201544431517920[93] = 0.0;
   out_3175201544431517920[94] = 0.0;
   out_3175201544431517920[95] = 1.0;
   out_3175201544431517920[96] = 0.0;
   out_3175201544431517920[97] = 0.0;
   out_3175201544431517920[98] = 0.0;
   out_3175201544431517920[99] = 0.0;
   out_3175201544431517920[100] = 0.0;
   out_3175201544431517920[101] = 0.0;
   out_3175201544431517920[102] = 0.0;
   out_3175201544431517920[103] = 0.0;
   out_3175201544431517920[104] = 0.0;
   out_3175201544431517920[105] = 0.0;
   out_3175201544431517920[106] = 0.0;
   out_3175201544431517920[107] = 0.0;
   out_3175201544431517920[108] = 0.0;
   out_3175201544431517920[109] = 0.0;
   out_3175201544431517920[110] = 0.0;
   out_3175201544431517920[111] = 0.0;
   out_3175201544431517920[112] = 0.0;
   out_3175201544431517920[113] = 0.0;
   out_3175201544431517920[114] = 1.0;
   out_3175201544431517920[115] = 0.0;
   out_3175201544431517920[116] = 0.0;
   out_3175201544431517920[117] = 0.0;
   out_3175201544431517920[118] = 0.0;
   out_3175201544431517920[119] = 0.0;
   out_3175201544431517920[120] = 0.0;
   out_3175201544431517920[121] = 0.0;
   out_3175201544431517920[122] = 0.0;
   out_3175201544431517920[123] = 0.0;
   out_3175201544431517920[124] = 0.0;
   out_3175201544431517920[125] = 0.0;
   out_3175201544431517920[126] = 0.0;
   out_3175201544431517920[127] = 0.0;
   out_3175201544431517920[128] = 0.0;
   out_3175201544431517920[129] = 0.0;
   out_3175201544431517920[130] = 0.0;
   out_3175201544431517920[131] = 0.0;
   out_3175201544431517920[132] = 0.0;
   out_3175201544431517920[133] = 1.0;
   out_3175201544431517920[134] = 0.0;
   out_3175201544431517920[135] = 0.0;
   out_3175201544431517920[136] = 0.0;
   out_3175201544431517920[137] = 0.0;
   out_3175201544431517920[138] = 0.0;
   out_3175201544431517920[139] = 0.0;
   out_3175201544431517920[140] = 0.0;
   out_3175201544431517920[141] = 0.0;
   out_3175201544431517920[142] = 0.0;
   out_3175201544431517920[143] = 0.0;
   out_3175201544431517920[144] = 0.0;
   out_3175201544431517920[145] = 0.0;
   out_3175201544431517920[146] = 0.0;
   out_3175201544431517920[147] = 0.0;
   out_3175201544431517920[148] = 0.0;
   out_3175201544431517920[149] = 0.0;
   out_3175201544431517920[150] = 0.0;
   out_3175201544431517920[151] = 0.0;
   out_3175201544431517920[152] = 1.0;
   out_3175201544431517920[153] = 0.0;
   out_3175201544431517920[154] = 0.0;
   out_3175201544431517920[155] = 0.0;
   out_3175201544431517920[156] = 0.0;
   out_3175201544431517920[157] = 0.0;
   out_3175201544431517920[158] = 0.0;
   out_3175201544431517920[159] = 0.0;
   out_3175201544431517920[160] = 0.0;
   out_3175201544431517920[161] = 0.0;
   out_3175201544431517920[162] = 0.0;
   out_3175201544431517920[163] = 0.0;
   out_3175201544431517920[164] = 0.0;
   out_3175201544431517920[165] = 0.0;
   out_3175201544431517920[166] = 0.0;
   out_3175201544431517920[167] = 0.0;
   out_3175201544431517920[168] = 0.0;
   out_3175201544431517920[169] = 0.0;
   out_3175201544431517920[170] = 0.0;
   out_3175201544431517920[171] = 1.0;
   out_3175201544431517920[172] = 0.0;
   out_3175201544431517920[173] = 0.0;
   out_3175201544431517920[174] = 0.0;
   out_3175201544431517920[175] = 0.0;
   out_3175201544431517920[176] = 0.0;
   out_3175201544431517920[177] = 0.0;
   out_3175201544431517920[178] = 0.0;
   out_3175201544431517920[179] = 0.0;
   out_3175201544431517920[180] = 0.0;
   out_3175201544431517920[181] = 0.0;
   out_3175201544431517920[182] = 0.0;
   out_3175201544431517920[183] = 0.0;
   out_3175201544431517920[184] = 0.0;
   out_3175201544431517920[185] = 0.0;
   out_3175201544431517920[186] = 0.0;
   out_3175201544431517920[187] = 0.0;
   out_3175201544431517920[188] = 0.0;
   out_3175201544431517920[189] = 0.0;
   out_3175201544431517920[190] = 1.0;
   out_3175201544431517920[191] = 0.0;
   out_3175201544431517920[192] = 0.0;
   out_3175201544431517920[193] = 0.0;
   out_3175201544431517920[194] = 0.0;
   out_3175201544431517920[195] = 0.0;
   out_3175201544431517920[196] = 0.0;
   out_3175201544431517920[197] = 0.0;
   out_3175201544431517920[198] = 0.0;
   out_3175201544431517920[199] = 0.0;
   out_3175201544431517920[200] = 0.0;
   out_3175201544431517920[201] = 0.0;
   out_3175201544431517920[202] = 0.0;
   out_3175201544431517920[203] = 0.0;
   out_3175201544431517920[204] = 0.0;
   out_3175201544431517920[205] = 0.0;
   out_3175201544431517920[206] = 0.0;
   out_3175201544431517920[207] = 0.0;
   out_3175201544431517920[208] = 0.0;
   out_3175201544431517920[209] = 1.0;
   out_3175201544431517920[210] = 0.0;
   out_3175201544431517920[211] = 0.0;
   out_3175201544431517920[212] = 0.0;
   out_3175201544431517920[213] = 0.0;
   out_3175201544431517920[214] = 0.0;
   out_3175201544431517920[215] = 0.0;
   out_3175201544431517920[216] = 0.0;
   out_3175201544431517920[217] = 0.0;
   out_3175201544431517920[218] = 0.0;
   out_3175201544431517920[219] = 0.0;
   out_3175201544431517920[220] = 0.0;
   out_3175201544431517920[221] = 0.0;
   out_3175201544431517920[222] = 0.0;
   out_3175201544431517920[223] = 0.0;
   out_3175201544431517920[224] = 0.0;
   out_3175201544431517920[225] = 0.0;
   out_3175201544431517920[226] = 0.0;
   out_3175201544431517920[227] = 0.0;
   out_3175201544431517920[228] = 1.0;
   out_3175201544431517920[229] = 0.0;
   out_3175201544431517920[230] = 0.0;
   out_3175201544431517920[231] = 0.0;
   out_3175201544431517920[232] = 0.0;
   out_3175201544431517920[233] = 0.0;
   out_3175201544431517920[234] = 0.0;
   out_3175201544431517920[235] = 0.0;
   out_3175201544431517920[236] = 0.0;
   out_3175201544431517920[237] = 0.0;
   out_3175201544431517920[238] = 0.0;
   out_3175201544431517920[239] = 0.0;
   out_3175201544431517920[240] = 0.0;
   out_3175201544431517920[241] = 0.0;
   out_3175201544431517920[242] = 0.0;
   out_3175201544431517920[243] = 0.0;
   out_3175201544431517920[244] = 0.0;
   out_3175201544431517920[245] = 0.0;
   out_3175201544431517920[246] = 0.0;
   out_3175201544431517920[247] = 1.0;
   out_3175201544431517920[248] = 0.0;
   out_3175201544431517920[249] = 0.0;
   out_3175201544431517920[250] = 0.0;
   out_3175201544431517920[251] = 0.0;
   out_3175201544431517920[252] = 0.0;
   out_3175201544431517920[253] = 0.0;
   out_3175201544431517920[254] = 0.0;
   out_3175201544431517920[255] = 0.0;
   out_3175201544431517920[256] = 0.0;
   out_3175201544431517920[257] = 0.0;
   out_3175201544431517920[258] = 0.0;
   out_3175201544431517920[259] = 0.0;
   out_3175201544431517920[260] = 0.0;
   out_3175201544431517920[261] = 0.0;
   out_3175201544431517920[262] = 0.0;
   out_3175201544431517920[263] = 0.0;
   out_3175201544431517920[264] = 0.0;
   out_3175201544431517920[265] = 0.0;
   out_3175201544431517920[266] = 1.0;
   out_3175201544431517920[267] = 0.0;
   out_3175201544431517920[268] = 0.0;
   out_3175201544431517920[269] = 0.0;
   out_3175201544431517920[270] = 0.0;
   out_3175201544431517920[271] = 0.0;
   out_3175201544431517920[272] = 0.0;
   out_3175201544431517920[273] = 0.0;
   out_3175201544431517920[274] = 0.0;
   out_3175201544431517920[275] = 0.0;
   out_3175201544431517920[276] = 0.0;
   out_3175201544431517920[277] = 0.0;
   out_3175201544431517920[278] = 0.0;
   out_3175201544431517920[279] = 0.0;
   out_3175201544431517920[280] = 0.0;
   out_3175201544431517920[281] = 0.0;
   out_3175201544431517920[282] = 0.0;
   out_3175201544431517920[283] = 0.0;
   out_3175201544431517920[284] = 0.0;
   out_3175201544431517920[285] = 1.0;
   out_3175201544431517920[286] = 0.0;
   out_3175201544431517920[287] = 0.0;
   out_3175201544431517920[288] = 0.0;
   out_3175201544431517920[289] = 0.0;
   out_3175201544431517920[290] = 0.0;
   out_3175201544431517920[291] = 0.0;
   out_3175201544431517920[292] = 0.0;
   out_3175201544431517920[293] = 0.0;
   out_3175201544431517920[294] = 0.0;
   out_3175201544431517920[295] = 0.0;
   out_3175201544431517920[296] = 0.0;
   out_3175201544431517920[297] = 0.0;
   out_3175201544431517920[298] = 0.0;
   out_3175201544431517920[299] = 0.0;
   out_3175201544431517920[300] = 0.0;
   out_3175201544431517920[301] = 0.0;
   out_3175201544431517920[302] = 0.0;
   out_3175201544431517920[303] = 0.0;
   out_3175201544431517920[304] = 1.0;
   out_3175201544431517920[305] = 0.0;
   out_3175201544431517920[306] = 0.0;
   out_3175201544431517920[307] = 0.0;
   out_3175201544431517920[308] = 0.0;
   out_3175201544431517920[309] = 0.0;
   out_3175201544431517920[310] = 0.0;
   out_3175201544431517920[311] = 0.0;
   out_3175201544431517920[312] = 0.0;
   out_3175201544431517920[313] = 0.0;
   out_3175201544431517920[314] = 0.0;
   out_3175201544431517920[315] = 0.0;
   out_3175201544431517920[316] = 0.0;
   out_3175201544431517920[317] = 0.0;
   out_3175201544431517920[318] = 0.0;
   out_3175201544431517920[319] = 0.0;
   out_3175201544431517920[320] = 0.0;
   out_3175201544431517920[321] = 0.0;
   out_3175201544431517920[322] = 0.0;
   out_3175201544431517920[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_3137715466953901023) {
   out_3137715466953901023[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_3137715466953901023[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_3137715466953901023[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_3137715466953901023[3] = dt*state[12] + state[3];
   out_3137715466953901023[4] = dt*state[13] + state[4];
   out_3137715466953901023[5] = dt*state[14] + state[5];
   out_3137715466953901023[6] = state[6];
   out_3137715466953901023[7] = state[7];
   out_3137715466953901023[8] = state[8];
   out_3137715466953901023[9] = state[9];
   out_3137715466953901023[10] = state[10];
   out_3137715466953901023[11] = state[11];
   out_3137715466953901023[12] = state[12];
   out_3137715466953901023[13] = state[13];
   out_3137715466953901023[14] = state[14];
   out_3137715466953901023[15] = state[15];
   out_3137715466953901023[16] = state[16];
   out_3137715466953901023[17] = state[17];
}
void F_fun(double *state, double dt, double *out_6832078600439762264) {
   out_6832078600439762264[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6832078600439762264[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6832078600439762264[2] = 0;
   out_6832078600439762264[3] = 0;
   out_6832078600439762264[4] = 0;
   out_6832078600439762264[5] = 0;
   out_6832078600439762264[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6832078600439762264[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6832078600439762264[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6832078600439762264[9] = 0;
   out_6832078600439762264[10] = 0;
   out_6832078600439762264[11] = 0;
   out_6832078600439762264[12] = 0;
   out_6832078600439762264[13] = 0;
   out_6832078600439762264[14] = 0;
   out_6832078600439762264[15] = 0;
   out_6832078600439762264[16] = 0;
   out_6832078600439762264[17] = 0;
   out_6832078600439762264[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6832078600439762264[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6832078600439762264[20] = 0;
   out_6832078600439762264[21] = 0;
   out_6832078600439762264[22] = 0;
   out_6832078600439762264[23] = 0;
   out_6832078600439762264[24] = 0;
   out_6832078600439762264[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6832078600439762264[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6832078600439762264[27] = 0;
   out_6832078600439762264[28] = 0;
   out_6832078600439762264[29] = 0;
   out_6832078600439762264[30] = 0;
   out_6832078600439762264[31] = 0;
   out_6832078600439762264[32] = 0;
   out_6832078600439762264[33] = 0;
   out_6832078600439762264[34] = 0;
   out_6832078600439762264[35] = 0;
   out_6832078600439762264[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6832078600439762264[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6832078600439762264[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6832078600439762264[39] = 0;
   out_6832078600439762264[40] = 0;
   out_6832078600439762264[41] = 0;
   out_6832078600439762264[42] = 0;
   out_6832078600439762264[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6832078600439762264[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6832078600439762264[45] = 0;
   out_6832078600439762264[46] = 0;
   out_6832078600439762264[47] = 0;
   out_6832078600439762264[48] = 0;
   out_6832078600439762264[49] = 0;
   out_6832078600439762264[50] = 0;
   out_6832078600439762264[51] = 0;
   out_6832078600439762264[52] = 0;
   out_6832078600439762264[53] = 0;
   out_6832078600439762264[54] = 0;
   out_6832078600439762264[55] = 0;
   out_6832078600439762264[56] = 0;
   out_6832078600439762264[57] = 1;
   out_6832078600439762264[58] = 0;
   out_6832078600439762264[59] = 0;
   out_6832078600439762264[60] = 0;
   out_6832078600439762264[61] = 0;
   out_6832078600439762264[62] = 0;
   out_6832078600439762264[63] = 0;
   out_6832078600439762264[64] = 0;
   out_6832078600439762264[65] = 0;
   out_6832078600439762264[66] = dt;
   out_6832078600439762264[67] = 0;
   out_6832078600439762264[68] = 0;
   out_6832078600439762264[69] = 0;
   out_6832078600439762264[70] = 0;
   out_6832078600439762264[71] = 0;
   out_6832078600439762264[72] = 0;
   out_6832078600439762264[73] = 0;
   out_6832078600439762264[74] = 0;
   out_6832078600439762264[75] = 0;
   out_6832078600439762264[76] = 1;
   out_6832078600439762264[77] = 0;
   out_6832078600439762264[78] = 0;
   out_6832078600439762264[79] = 0;
   out_6832078600439762264[80] = 0;
   out_6832078600439762264[81] = 0;
   out_6832078600439762264[82] = 0;
   out_6832078600439762264[83] = 0;
   out_6832078600439762264[84] = 0;
   out_6832078600439762264[85] = dt;
   out_6832078600439762264[86] = 0;
   out_6832078600439762264[87] = 0;
   out_6832078600439762264[88] = 0;
   out_6832078600439762264[89] = 0;
   out_6832078600439762264[90] = 0;
   out_6832078600439762264[91] = 0;
   out_6832078600439762264[92] = 0;
   out_6832078600439762264[93] = 0;
   out_6832078600439762264[94] = 0;
   out_6832078600439762264[95] = 1;
   out_6832078600439762264[96] = 0;
   out_6832078600439762264[97] = 0;
   out_6832078600439762264[98] = 0;
   out_6832078600439762264[99] = 0;
   out_6832078600439762264[100] = 0;
   out_6832078600439762264[101] = 0;
   out_6832078600439762264[102] = 0;
   out_6832078600439762264[103] = 0;
   out_6832078600439762264[104] = dt;
   out_6832078600439762264[105] = 0;
   out_6832078600439762264[106] = 0;
   out_6832078600439762264[107] = 0;
   out_6832078600439762264[108] = 0;
   out_6832078600439762264[109] = 0;
   out_6832078600439762264[110] = 0;
   out_6832078600439762264[111] = 0;
   out_6832078600439762264[112] = 0;
   out_6832078600439762264[113] = 0;
   out_6832078600439762264[114] = 1;
   out_6832078600439762264[115] = 0;
   out_6832078600439762264[116] = 0;
   out_6832078600439762264[117] = 0;
   out_6832078600439762264[118] = 0;
   out_6832078600439762264[119] = 0;
   out_6832078600439762264[120] = 0;
   out_6832078600439762264[121] = 0;
   out_6832078600439762264[122] = 0;
   out_6832078600439762264[123] = 0;
   out_6832078600439762264[124] = 0;
   out_6832078600439762264[125] = 0;
   out_6832078600439762264[126] = 0;
   out_6832078600439762264[127] = 0;
   out_6832078600439762264[128] = 0;
   out_6832078600439762264[129] = 0;
   out_6832078600439762264[130] = 0;
   out_6832078600439762264[131] = 0;
   out_6832078600439762264[132] = 0;
   out_6832078600439762264[133] = 1;
   out_6832078600439762264[134] = 0;
   out_6832078600439762264[135] = 0;
   out_6832078600439762264[136] = 0;
   out_6832078600439762264[137] = 0;
   out_6832078600439762264[138] = 0;
   out_6832078600439762264[139] = 0;
   out_6832078600439762264[140] = 0;
   out_6832078600439762264[141] = 0;
   out_6832078600439762264[142] = 0;
   out_6832078600439762264[143] = 0;
   out_6832078600439762264[144] = 0;
   out_6832078600439762264[145] = 0;
   out_6832078600439762264[146] = 0;
   out_6832078600439762264[147] = 0;
   out_6832078600439762264[148] = 0;
   out_6832078600439762264[149] = 0;
   out_6832078600439762264[150] = 0;
   out_6832078600439762264[151] = 0;
   out_6832078600439762264[152] = 1;
   out_6832078600439762264[153] = 0;
   out_6832078600439762264[154] = 0;
   out_6832078600439762264[155] = 0;
   out_6832078600439762264[156] = 0;
   out_6832078600439762264[157] = 0;
   out_6832078600439762264[158] = 0;
   out_6832078600439762264[159] = 0;
   out_6832078600439762264[160] = 0;
   out_6832078600439762264[161] = 0;
   out_6832078600439762264[162] = 0;
   out_6832078600439762264[163] = 0;
   out_6832078600439762264[164] = 0;
   out_6832078600439762264[165] = 0;
   out_6832078600439762264[166] = 0;
   out_6832078600439762264[167] = 0;
   out_6832078600439762264[168] = 0;
   out_6832078600439762264[169] = 0;
   out_6832078600439762264[170] = 0;
   out_6832078600439762264[171] = 1;
   out_6832078600439762264[172] = 0;
   out_6832078600439762264[173] = 0;
   out_6832078600439762264[174] = 0;
   out_6832078600439762264[175] = 0;
   out_6832078600439762264[176] = 0;
   out_6832078600439762264[177] = 0;
   out_6832078600439762264[178] = 0;
   out_6832078600439762264[179] = 0;
   out_6832078600439762264[180] = 0;
   out_6832078600439762264[181] = 0;
   out_6832078600439762264[182] = 0;
   out_6832078600439762264[183] = 0;
   out_6832078600439762264[184] = 0;
   out_6832078600439762264[185] = 0;
   out_6832078600439762264[186] = 0;
   out_6832078600439762264[187] = 0;
   out_6832078600439762264[188] = 0;
   out_6832078600439762264[189] = 0;
   out_6832078600439762264[190] = 1;
   out_6832078600439762264[191] = 0;
   out_6832078600439762264[192] = 0;
   out_6832078600439762264[193] = 0;
   out_6832078600439762264[194] = 0;
   out_6832078600439762264[195] = 0;
   out_6832078600439762264[196] = 0;
   out_6832078600439762264[197] = 0;
   out_6832078600439762264[198] = 0;
   out_6832078600439762264[199] = 0;
   out_6832078600439762264[200] = 0;
   out_6832078600439762264[201] = 0;
   out_6832078600439762264[202] = 0;
   out_6832078600439762264[203] = 0;
   out_6832078600439762264[204] = 0;
   out_6832078600439762264[205] = 0;
   out_6832078600439762264[206] = 0;
   out_6832078600439762264[207] = 0;
   out_6832078600439762264[208] = 0;
   out_6832078600439762264[209] = 1;
   out_6832078600439762264[210] = 0;
   out_6832078600439762264[211] = 0;
   out_6832078600439762264[212] = 0;
   out_6832078600439762264[213] = 0;
   out_6832078600439762264[214] = 0;
   out_6832078600439762264[215] = 0;
   out_6832078600439762264[216] = 0;
   out_6832078600439762264[217] = 0;
   out_6832078600439762264[218] = 0;
   out_6832078600439762264[219] = 0;
   out_6832078600439762264[220] = 0;
   out_6832078600439762264[221] = 0;
   out_6832078600439762264[222] = 0;
   out_6832078600439762264[223] = 0;
   out_6832078600439762264[224] = 0;
   out_6832078600439762264[225] = 0;
   out_6832078600439762264[226] = 0;
   out_6832078600439762264[227] = 0;
   out_6832078600439762264[228] = 1;
   out_6832078600439762264[229] = 0;
   out_6832078600439762264[230] = 0;
   out_6832078600439762264[231] = 0;
   out_6832078600439762264[232] = 0;
   out_6832078600439762264[233] = 0;
   out_6832078600439762264[234] = 0;
   out_6832078600439762264[235] = 0;
   out_6832078600439762264[236] = 0;
   out_6832078600439762264[237] = 0;
   out_6832078600439762264[238] = 0;
   out_6832078600439762264[239] = 0;
   out_6832078600439762264[240] = 0;
   out_6832078600439762264[241] = 0;
   out_6832078600439762264[242] = 0;
   out_6832078600439762264[243] = 0;
   out_6832078600439762264[244] = 0;
   out_6832078600439762264[245] = 0;
   out_6832078600439762264[246] = 0;
   out_6832078600439762264[247] = 1;
   out_6832078600439762264[248] = 0;
   out_6832078600439762264[249] = 0;
   out_6832078600439762264[250] = 0;
   out_6832078600439762264[251] = 0;
   out_6832078600439762264[252] = 0;
   out_6832078600439762264[253] = 0;
   out_6832078600439762264[254] = 0;
   out_6832078600439762264[255] = 0;
   out_6832078600439762264[256] = 0;
   out_6832078600439762264[257] = 0;
   out_6832078600439762264[258] = 0;
   out_6832078600439762264[259] = 0;
   out_6832078600439762264[260] = 0;
   out_6832078600439762264[261] = 0;
   out_6832078600439762264[262] = 0;
   out_6832078600439762264[263] = 0;
   out_6832078600439762264[264] = 0;
   out_6832078600439762264[265] = 0;
   out_6832078600439762264[266] = 1;
   out_6832078600439762264[267] = 0;
   out_6832078600439762264[268] = 0;
   out_6832078600439762264[269] = 0;
   out_6832078600439762264[270] = 0;
   out_6832078600439762264[271] = 0;
   out_6832078600439762264[272] = 0;
   out_6832078600439762264[273] = 0;
   out_6832078600439762264[274] = 0;
   out_6832078600439762264[275] = 0;
   out_6832078600439762264[276] = 0;
   out_6832078600439762264[277] = 0;
   out_6832078600439762264[278] = 0;
   out_6832078600439762264[279] = 0;
   out_6832078600439762264[280] = 0;
   out_6832078600439762264[281] = 0;
   out_6832078600439762264[282] = 0;
   out_6832078600439762264[283] = 0;
   out_6832078600439762264[284] = 0;
   out_6832078600439762264[285] = 1;
   out_6832078600439762264[286] = 0;
   out_6832078600439762264[287] = 0;
   out_6832078600439762264[288] = 0;
   out_6832078600439762264[289] = 0;
   out_6832078600439762264[290] = 0;
   out_6832078600439762264[291] = 0;
   out_6832078600439762264[292] = 0;
   out_6832078600439762264[293] = 0;
   out_6832078600439762264[294] = 0;
   out_6832078600439762264[295] = 0;
   out_6832078600439762264[296] = 0;
   out_6832078600439762264[297] = 0;
   out_6832078600439762264[298] = 0;
   out_6832078600439762264[299] = 0;
   out_6832078600439762264[300] = 0;
   out_6832078600439762264[301] = 0;
   out_6832078600439762264[302] = 0;
   out_6832078600439762264[303] = 0;
   out_6832078600439762264[304] = 1;
   out_6832078600439762264[305] = 0;
   out_6832078600439762264[306] = 0;
   out_6832078600439762264[307] = 0;
   out_6832078600439762264[308] = 0;
   out_6832078600439762264[309] = 0;
   out_6832078600439762264[310] = 0;
   out_6832078600439762264[311] = 0;
   out_6832078600439762264[312] = 0;
   out_6832078600439762264[313] = 0;
   out_6832078600439762264[314] = 0;
   out_6832078600439762264[315] = 0;
   out_6832078600439762264[316] = 0;
   out_6832078600439762264[317] = 0;
   out_6832078600439762264[318] = 0;
   out_6832078600439762264[319] = 0;
   out_6832078600439762264[320] = 0;
   out_6832078600439762264[321] = 0;
   out_6832078600439762264[322] = 0;
   out_6832078600439762264[323] = 1;
}
void h_4(double *state, double *unused, double *out_2635444198400900204) {
   out_2635444198400900204[0] = state[6] + state[9];
   out_2635444198400900204[1] = state[7] + state[10];
   out_2635444198400900204[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_4373149026314416024) {
   out_4373149026314416024[0] = 0;
   out_4373149026314416024[1] = 0;
   out_4373149026314416024[2] = 0;
   out_4373149026314416024[3] = 0;
   out_4373149026314416024[4] = 0;
   out_4373149026314416024[5] = 0;
   out_4373149026314416024[6] = 1;
   out_4373149026314416024[7] = 0;
   out_4373149026314416024[8] = 0;
   out_4373149026314416024[9] = 1;
   out_4373149026314416024[10] = 0;
   out_4373149026314416024[11] = 0;
   out_4373149026314416024[12] = 0;
   out_4373149026314416024[13] = 0;
   out_4373149026314416024[14] = 0;
   out_4373149026314416024[15] = 0;
   out_4373149026314416024[16] = 0;
   out_4373149026314416024[17] = 0;
   out_4373149026314416024[18] = 0;
   out_4373149026314416024[19] = 0;
   out_4373149026314416024[20] = 0;
   out_4373149026314416024[21] = 0;
   out_4373149026314416024[22] = 0;
   out_4373149026314416024[23] = 0;
   out_4373149026314416024[24] = 0;
   out_4373149026314416024[25] = 1;
   out_4373149026314416024[26] = 0;
   out_4373149026314416024[27] = 0;
   out_4373149026314416024[28] = 1;
   out_4373149026314416024[29] = 0;
   out_4373149026314416024[30] = 0;
   out_4373149026314416024[31] = 0;
   out_4373149026314416024[32] = 0;
   out_4373149026314416024[33] = 0;
   out_4373149026314416024[34] = 0;
   out_4373149026314416024[35] = 0;
   out_4373149026314416024[36] = 0;
   out_4373149026314416024[37] = 0;
   out_4373149026314416024[38] = 0;
   out_4373149026314416024[39] = 0;
   out_4373149026314416024[40] = 0;
   out_4373149026314416024[41] = 0;
   out_4373149026314416024[42] = 0;
   out_4373149026314416024[43] = 0;
   out_4373149026314416024[44] = 1;
   out_4373149026314416024[45] = 0;
   out_4373149026314416024[46] = 0;
   out_4373149026314416024[47] = 1;
   out_4373149026314416024[48] = 0;
   out_4373149026314416024[49] = 0;
   out_4373149026314416024[50] = 0;
   out_4373149026314416024[51] = 0;
   out_4373149026314416024[52] = 0;
   out_4373149026314416024[53] = 0;
}
void h_10(double *state, double *unused, double *out_435554812519032968) {
   out_435554812519032968[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_435554812519032968[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_435554812519032968[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_4773197802551565504) {
   out_4773197802551565504[0] = 0;
   out_4773197802551565504[1] = 9.8100000000000005*cos(state[1]);
   out_4773197802551565504[2] = 0;
   out_4773197802551565504[3] = 0;
   out_4773197802551565504[4] = -state[8];
   out_4773197802551565504[5] = state[7];
   out_4773197802551565504[6] = 0;
   out_4773197802551565504[7] = state[5];
   out_4773197802551565504[8] = -state[4];
   out_4773197802551565504[9] = 0;
   out_4773197802551565504[10] = 0;
   out_4773197802551565504[11] = 0;
   out_4773197802551565504[12] = 1;
   out_4773197802551565504[13] = 0;
   out_4773197802551565504[14] = 0;
   out_4773197802551565504[15] = 1;
   out_4773197802551565504[16] = 0;
   out_4773197802551565504[17] = 0;
   out_4773197802551565504[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_4773197802551565504[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_4773197802551565504[20] = 0;
   out_4773197802551565504[21] = state[8];
   out_4773197802551565504[22] = 0;
   out_4773197802551565504[23] = -state[6];
   out_4773197802551565504[24] = -state[5];
   out_4773197802551565504[25] = 0;
   out_4773197802551565504[26] = state[3];
   out_4773197802551565504[27] = 0;
   out_4773197802551565504[28] = 0;
   out_4773197802551565504[29] = 0;
   out_4773197802551565504[30] = 0;
   out_4773197802551565504[31] = 1;
   out_4773197802551565504[32] = 0;
   out_4773197802551565504[33] = 0;
   out_4773197802551565504[34] = 1;
   out_4773197802551565504[35] = 0;
   out_4773197802551565504[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_4773197802551565504[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_4773197802551565504[38] = 0;
   out_4773197802551565504[39] = -state[7];
   out_4773197802551565504[40] = state[6];
   out_4773197802551565504[41] = 0;
   out_4773197802551565504[42] = state[4];
   out_4773197802551565504[43] = -state[3];
   out_4773197802551565504[44] = 0;
   out_4773197802551565504[45] = 0;
   out_4773197802551565504[46] = 0;
   out_4773197802551565504[47] = 0;
   out_4773197802551565504[48] = 0;
   out_4773197802551565504[49] = 0;
   out_4773197802551565504[50] = 1;
   out_4773197802551565504[51] = 0;
   out_4773197802551565504[52] = 0;
   out_4773197802551565504[53] = 1;
}
void h_13(double *state, double *unused, double *out_2783357447860910290) {
   out_2783357447860910290[0] = state[3];
   out_2783357447860910290[1] = state[4];
   out_2783357447860910290[2] = state[5];
}
void H_13(double *state, double *unused, double *out_7585422851646748825) {
   out_7585422851646748825[0] = 0;
   out_7585422851646748825[1] = 0;
   out_7585422851646748825[2] = 0;
   out_7585422851646748825[3] = 1;
   out_7585422851646748825[4] = 0;
   out_7585422851646748825[5] = 0;
   out_7585422851646748825[6] = 0;
   out_7585422851646748825[7] = 0;
   out_7585422851646748825[8] = 0;
   out_7585422851646748825[9] = 0;
   out_7585422851646748825[10] = 0;
   out_7585422851646748825[11] = 0;
   out_7585422851646748825[12] = 0;
   out_7585422851646748825[13] = 0;
   out_7585422851646748825[14] = 0;
   out_7585422851646748825[15] = 0;
   out_7585422851646748825[16] = 0;
   out_7585422851646748825[17] = 0;
   out_7585422851646748825[18] = 0;
   out_7585422851646748825[19] = 0;
   out_7585422851646748825[20] = 0;
   out_7585422851646748825[21] = 0;
   out_7585422851646748825[22] = 1;
   out_7585422851646748825[23] = 0;
   out_7585422851646748825[24] = 0;
   out_7585422851646748825[25] = 0;
   out_7585422851646748825[26] = 0;
   out_7585422851646748825[27] = 0;
   out_7585422851646748825[28] = 0;
   out_7585422851646748825[29] = 0;
   out_7585422851646748825[30] = 0;
   out_7585422851646748825[31] = 0;
   out_7585422851646748825[32] = 0;
   out_7585422851646748825[33] = 0;
   out_7585422851646748825[34] = 0;
   out_7585422851646748825[35] = 0;
   out_7585422851646748825[36] = 0;
   out_7585422851646748825[37] = 0;
   out_7585422851646748825[38] = 0;
   out_7585422851646748825[39] = 0;
   out_7585422851646748825[40] = 0;
   out_7585422851646748825[41] = 1;
   out_7585422851646748825[42] = 0;
   out_7585422851646748825[43] = 0;
   out_7585422851646748825[44] = 0;
   out_7585422851646748825[45] = 0;
   out_7585422851646748825[46] = 0;
   out_7585422851646748825[47] = 0;
   out_7585422851646748825[48] = 0;
   out_7585422851646748825[49] = 0;
   out_7585422851646748825[50] = 0;
   out_7585422851646748825[51] = 0;
   out_7585422851646748825[52] = 0;
   out_7585422851646748825[53] = 0;
}
void h_14(double *state, double *unused, double *out_6002180163831293807) {
   out_6002180163831293807[0] = state[6];
   out_6002180163831293807[1] = state[7];
   out_6002180163831293807[2] = state[8];
}
void H_14(double *state, double *unused, double *out_1290360594019043728) {
   out_1290360594019043728[0] = 0;
   out_1290360594019043728[1] = 0;
   out_1290360594019043728[2] = 0;
   out_1290360594019043728[3] = 0;
   out_1290360594019043728[4] = 0;
   out_1290360594019043728[5] = 0;
   out_1290360594019043728[6] = 1;
   out_1290360594019043728[7] = 0;
   out_1290360594019043728[8] = 0;
   out_1290360594019043728[9] = 0;
   out_1290360594019043728[10] = 0;
   out_1290360594019043728[11] = 0;
   out_1290360594019043728[12] = 0;
   out_1290360594019043728[13] = 0;
   out_1290360594019043728[14] = 0;
   out_1290360594019043728[15] = 0;
   out_1290360594019043728[16] = 0;
   out_1290360594019043728[17] = 0;
   out_1290360594019043728[18] = 0;
   out_1290360594019043728[19] = 0;
   out_1290360594019043728[20] = 0;
   out_1290360594019043728[21] = 0;
   out_1290360594019043728[22] = 0;
   out_1290360594019043728[23] = 0;
   out_1290360594019043728[24] = 0;
   out_1290360594019043728[25] = 1;
   out_1290360594019043728[26] = 0;
   out_1290360594019043728[27] = 0;
   out_1290360594019043728[28] = 0;
   out_1290360594019043728[29] = 0;
   out_1290360594019043728[30] = 0;
   out_1290360594019043728[31] = 0;
   out_1290360594019043728[32] = 0;
   out_1290360594019043728[33] = 0;
   out_1290360594019043728[34] = 0;
   out_1290360594019043728[35] = 0;
   out_1290360594019043728[36] = 0;
   out_1290360594019043728[37] = 0;
   out_1290360594019043728[38] = 0;
   out_1290360594019043728[39] = 0;
   out_1290360594019043728[40] = 0;
   out_1290360594019043728[41] = 0;
   out_1290360594019043728[42] = 0;
   out_1290360594019043728[43] = 0;
   out_1290360594019043728[44] = 1;
   out_1290360594019043728[45] = 0;
   out_1290360594019043728[46] = 0;
   out_1290360594019043728[47] = 0;
   out_1290360594019043728[48] = 0;
   out_1290360594019043728[49] = 0;
   out_1290360594019043728[50] = 0;
   out_1290360594019043728[51] = 0;
   out_1290360594019043728[52] = 0;
   out_1290360594019043728[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_2801247145689855202) {
  err_fun(nom_x, delta_x, out_2801247145689855202);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_8569396437409459699) {
  inv_err_fun(nom_x, true_x, out_8569396437409459699);
}
void pose_H_mod_fun(double *state, double *out_3175201544431517920) {
  H_mod_fun(state, out_3175201544431517920);
}
void pose_f_fun(double *state, double dt, double *out_3137715466953901023) {
  f_fun(state,  dt, out_3137715466953901023);
}
void pose_F_fun(double *state, double dt, double *out_6832078600439762264) {
  F_fun(state,  dt, out_6832078600439762264);
}
void pose_h_4(double *state, double *unused, double *out_2635444198400900204) {
  h_4(state, unused, out_2635444198400900204);
}
void pose_H_4(double *state, double *unused, double *out_4373149026314416024) {
  H_4(state, unused, out_4373149026314416024);
}
void pose_h_10(double *state, double *unused, double *out_435554812519032968) {
  h_10(state, unused, out_435554812519032968);
}
void pose_H_10(double *state, double *unused, double *out_4773197802551565504) {
  H_10(state, unused, out_4773197802551565504);
}
void pose_h_13(double *state, double *unused, double *out_2783357447860910290) {
  h_13(state, unused, out_2783357447860910290);
}
void pose_H_13(double *state, double *unused, double *out_7585422851646748825) {
  H_13(state, unused, out_7585422851646748825);
}
void pose_h_14(double *state, double *unused, double *out_6002180163831293807) {
  h_14(state, unused, out_6002180163831293807);
}
void pose_H_14(double *state, double *unused, double *out_1290360594019043728) {
  H_14(state, unused, out_1290360594019043728);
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
