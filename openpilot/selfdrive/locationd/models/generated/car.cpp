#include "car.h"

namespace {
#define DIM 9
#define EDIM 9
#define MEDIM 9
typedef void (*Hfun)(double *, double *, double *);

double rotational_inertia;

void set_rotational_inertia(double x){ rotational_inertia = x;}

double center_to_front;

void set_center_to_front(double x){ center_to_front = x;}

double center_to_rear;

void set_center_to_rear(double x){ center_to_rear = x;}

double stiffness_front;

void set_stiffness_front(double x){ stiffness_front = x;}

double stiffness_rear;

void set_stiffness_rear(double x){ stiffness_rear = x;}
const static double MAHA_THRESH_25 = 3.8414588206941227;
const static double MAHA_THRESH_24 = 5.991464547107981;
const static double MAHA_THRESH_30 = 3.8414588206941227;
const static double MAHA_THRESH_26 = 3.8414588206941227;
const static double MAHA_THRESH_27 = 3.8414588206941227;
const static double MAHA_THRESH_29 = 3.8414588206941227;
const static double MAHA_THRESH_28 = 3.8414588206941227;
const static double MAHA_THRESH_31 = 3.8414588206941227;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_6520270524238564409) {
   out_6520270524238564409[0] = delta_x[0] + nom_x[0];
   out_6520270524238564409[1] = delta_x[1] + nom_x[1];
   out_6520270524238564409[2] = delta_x[2] + nom_x[2];
   out_6520270524238564409[3] = delta_x[3] + nom_x[3];
   out_6520270524238564409[4] = delta_x[4] + nom_x[4];
   out_6520270524238564409[5] = delta_x[5] + nom_x[5];
   out_6520270524238564409[6] = delta_x[6] + nom_x[6];
   out_6520270524238564409[7] = delta_x[7] + nom_x[7];
   out_6520270524238564409[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_2758862766558849404) {
   out_2758862766558849404[0] = -nom_x[0] + true_x[0];
   out_2758862766558849404[1] = -nom_x[1] + true_x[1];
   out_2758862766558849404[2] = -nom_x[2] + true_x[2];
   out_2758862766558849404[3] = -nom_x[3] + true_x[3];
   out_2758862766558849404[4] = -nom_x[4] + true_x[4];
   out_2758862766558849404[5] = -nom_x[5] + true_x[5];
   out_2758862766558849404[6] = -nom_x[6] + true_x[6];
   out_2758862766558849404[7] = -nom_x[7] + true_x[7];
   out_2758862766558849404[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_5296862896546188965) {
   out_5296862896546188965[0] = 1.0;
   out_5296862896546188965[1] = 0.0;
   out_5296862896546188965[2] = 0.0;
   out_5296862896546188965[3] = 0.0;
   out_5296862896546188965[4] = 0.0;
   out_5296862896546188965[5] = 0.0;
   out_5296862896546188965[6] = 0.0;
   out_5296862896546188965[7] = 0.0;
   out_5296862896546188965[8] = 0.0;
   out_5296862896546188965[9] = 0.0;
   out_5296862896546188965[10] = 1.0;
   out_5296862896546188965[11] = 0.0;
   out_5296862896546188965[12] = 0.0;
   out_5296862896546188965[13] = 0.0;
   out_5296862896546188965[14] = 0.0;
   out_5296862896546188965[15] = 0.0;
   out_5296862896546188965[16] = 0.0;
   out_5296862896546188965[17] = 0.0;
   out_5296862896546188965[18] = 0.0;
   out_5296862896546188965[19] = 0.0;
   out_5296862896546188965[20] = 1.0;
   out_5296862896546188965[21] = 0.0;
   out_5296862896546188965[22] = 0.0;
   out_5296862896546188965[23] = 0.0;
   out_5296862896546188965[24] = 0.0;
   out_5296862896546188965[25] = 0.0;
   out_5296862896546188965[26] = 0.0;
   out_5296862896546188965[27] = 0.0;
   out_5296862896546188965[28] = 0.0;
   out_5296862896546188965[29] = 0.0;
   out_5296862896546188965[30] = 1.0;
   out_5296862896546188965[31] = 0.0;
   out_5296862896546188965[32] = 0.0;
   out_5296862896546188965[33] = 0.0;
   out_5296862896546188965[34] = 0.0;
   out_5296862896546188965[35] = 0.0;
   out_5296862896546188965[36] = 0.0;
   out_5296862896546188965[37] = 0.0;
   out_5296862896546188965[38] = 0.0;
   out_5296862896546188965[39] = 0.0;
   out_5296862896546188965[40] = 1.0;
   out_5296862896546188965[41] = 0.0;
   out_5296862896546188965[42] = 0.0;
   out_5296862896546188965[43] = 0.0;
   out_5296862896546188965[44] = 0.0;
   out_5296862896546188965[45] = 0.0;
   out_5296862896546188965[46] = 0.0;
   out_5296862896546188965[47] = 0.0;
   out_5296862896546188965[48] = 0.0;
   out_5296862896546188965[49] = 0.0;
   out_5296862896546188965[50] = 1.0;
   out_5296862896546188965[51] = 0.0;
   out_5296862896546188965[52] = 0.0;
   out_5296862896546188965[53] = 0.0;
   out_5296862896546188965[54] = 0.0;
   out_5296862896546188965[55] = 0.0;
   out_5296862896546188965[56] = 0.0;
   out_5296862896546188965[57] = 0.0;
   out_5296862896546188965[58] = 0.0;
   out_5296862896546188965[59] = 0.0;
   out_5296862896546188965[60] = 1.0;
   out_5296862896546188965[61] = 0.0;
   out_5296862896546188965[62] = 0.0;
   out_5296862896546188965[63] = 0.0;
   out_5296862896546188965[64] = 0.0;
   out_5296862896546188965[65] = 0.0;
   out_5296862896546188965[66] = 0.0;
   out_5296862896546188965[67] = 0.0;
   out_5296862896546188965[68] = 0.0;
   out_5296862896546188965[69] = 0.0;
   out_5296862896546188965[70] = 1.0;
   out_5296862896546188965[71] = 0.0;
   out_5296862896546188965[72] = 0.0;
   out_5296862896546188965[73] = 0.0;
   out_5296862896546188965[74] = 0.0;
   out_5296862896546188965[75] = 0.0;
   out_5296862896546188965[76] = 0.0;
   out_5296862896546188965[77] = 0.0;
   out_5296862896546188965[78] = 0.0;
   out_5296862896546188965[79] = 0.0;
   out_5296862896546188965[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_7575844436998076864) {
   out_7575844436998076864[0] = state[0];
   out_7575844436998076864[1] = state[1];
   out_7575844436998076864[2] = state[2];
   out_7575844436998076864[3] = state[3];
   out_7575844436998076864[4] = state[4];
   out_7575844436998076864[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_7575844436998076864[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_7575844436998076864[7] = state[7];
   out_7575844436998076864[8] = state[8];
}
void F_fun(double *state, double dt, double *out_3130940196321989432) {
   out_3130940196321989432[0] = 1;
   out_3130940196321989432[1] = 0;
   out_3130940196321989432[2] = 0;
   out_3130940196321989432[3] = 0;
   out_3130940196321989432[4] = 0;
   out_3130940196321989432[5] = 0;
   out_3130940196321989432[6] = 0;
   out_3130940196321989432[7] = 0;
   out_3130940196321989432[8] = 0;
   out_3130940196321989432[9] = 0;
   out_3130940196321989432[10] = 1;
   out_3130940196321989432[11] = 0;
   out_3130940196321989432[12] = 0;
   out_3130940196321989432[13] = 0;
   out_3130940196321989432[14] = 0;
   out_3130940196321989432[15] = 0;
   out_3130940196321989432[16] = 0;
   out_3130940196321989432[17] = 0;
   out_3130940196321989432[18] = 0;
   out_3130940196321989432[19] = 0;
   out_3130940196321989432[20] = 1;
   out_3130940196321989432[21] = 0;
   out_3130940196321989432[22] = 0;
   out_3130940196321989432[23] = 0;
   out_3130940196321989432[24] = 0;
   out_3130940196321989432[25] = 0;
   out_3130940196321989432[26] = 0;
   out_3130940196321989432[27] = 0;
   out_3130940196321989432[28] = 0;
   out_3130940196321989432[29] = 0;
   out_3130940196321989432[30] = 1;
   out_3130940196321989432[31] = 0;
   out_3130940196321989432[32] = 0;
   out_3130940196321989432[33] = 0;
   out_3130940196321989432[34] = 0;
   out_3130940196321989432[35] = 0;
   out_3130940196321989432[36] = 0;
   out_3130940196321989432[37] = 0;
   out_3130940196321989432[38] = 0;
   out_3130940196321989432[39] = 0;
   out_3130940196321989432[40] = 1;
   out_3130940196321989432[41] = 0;
   out_3130940196321989432[42] = 0;
   out_3130940196321989432[43] = 0;
   out_3130940196321989432[44] = 0;
   out_3130940196321989432[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_3130940196321989432[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_3130940196321989432[47] = -dt*stiffness_front*state[0]/state[1];
   out_3130940196321989432[48] = -dt*stiffness_front*state[0]/state[1];
   out_3130940196321989432[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_3130940196321989432[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_3130940196321989432[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_3130940196321989432[52] = dt*stiffness_front*state[0]/state[1];
   out_3130940196321989432[53] = -9.8100000000000005*dt;
   out_3130940196321989432[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_3130940196321989432[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_3130940196321989432[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_3130940196321989432[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_3130940196321989432[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_3130940196321989432[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_3130940196321989432[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_3130940196321989432[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_3130940196321989432[62] = 0;
   out_3130940196321989432[63] = 0;
   out_3130940196321989432[64] = 0;
   out_3130940196321989432[65] = 0;
   out_3130940196321989432[66] = 0;
   out_3130940196321989432[67] = 0;
   out_3130940196321989432[68] = 0;
   out_3130940196321989432[69] = 0;
   out_3130940196321989432[70] = 1;
   out_3130940196321989432[71] = 0;
   out_3130940196321989432[72] = 0;
   out_3130940196321989432[73] = 0;
   out_3130940196321989432[74] = 0;
   out_3130940196321989432[75] = 0;
   out_3130940196321989432[76] = 0;
   out_3130940196321989432[77] = 0;
   out_3130940196321989432[78] = 0;
   out_3130940196321989432[79] = 0;
   out_3130940196321989432[80] = 1;
}
void h_25(double *state, double *unused, double *out_5475261038183761856) {
   out_5475261038183761856[0] = state[6];
}
void H_25(double *state, double *unused, double *out_1811795600487211115) {
   out_1811795600487211115[0] = 0;
   out_1811795600487211115[1] = 0;
   out_1811795600487211115[2] = 0;
   out_1811795600487211115[3] = 0;
   out_1811795600487211115[4] = 0;
   out_1811795600487211115[5] = 0;
   out_1811795600487211115[6] = 1;
   out_1811795600487211115[7] = 0;
   out_1811795600487211115[8] = 0;
}
void h_24(double *state, double *unused, double *out_1167918916743986223) {
   out_1167918916743986223[0] = state[4];
   out_1167918916743986223[1] = state[5];
}
void H_24(double *state, double *unused, double *out_4037503384466079677) {
   out_4037503384466079677[0] = 0;
   out_4037503384466079677[1] = 0;
   out_4037503384466079677[2] = 0;
   out_4037503384466079677[3] = 0;
   out_4037503384466079677[4] = 1;
   out_4037503384466079677[5] = 0;
   out_4037503384466079677[6] = 0;
   out_4037503384466079677[7] = 0;
   out_4037503384466079677[8] = 0;
   out_4037503384466079677[9] = 0;
   out_4037503384466079677[10] = 0;
   out_4037503384466079677[11] = 0;
   out_4037503384466079677[12] = 0;
   out_4037503384466079677[13] = 0;
   out_4037503384466079677[14] = 1;
   out_4037503384466079677[15] = 0;
   out_4037503384466079677[16] = 0;
   out_4037503384466079677[17] = 0;
}
void h_30(double *state, double *unused, double *out_9112710566437784206) {
   out_9112710566437784206[0] = state[4];
}
void H_30(double *state, double *unused, double *out_8728485941978827870) {
   out_8728485941978827870[0] = 0;
   out_8728485941978827870[1] = 0;
   out_8728485941978827870[2] = 0;
   out_8728485941978827870[3] = 0;
   out_8728485941978827870[4] = 1;
   out_8728485941978827870[5] = 0;
   out_8728485941978827870[6] = 0;
   out_8728485941978827870[7] = 0;
   out_8728485941978827870[8] = 0;
}
void h_26(double *state, double *unused, double *out_7440902935203948705) {
   out_7440902935203948705[0] = state[7];
}
void H_26(double *state, double *unused, double *out_1929707718386845109) {
   out_1929707718386845109[0] = 0;
   out_1929707718386845109[1] = 0;
   out_1929707718386845109[2] = 0;
   out_1929707718386845109[3] = 0;
   out_1929707718386845109[4] = 0;
   out_1929707718386845109[5] = 0;
   out_1929707718386845109[6] = 0;
   out_1929707718386845109[7] = 1;
   out_1929707718386845109[8] = 0;
}
void h_27(double *state, double *unused, double *out_4307517237107620119) {
   out_4307517237107620119[0] = state[3];
}
void H_27(double *state, double *unused, double *out_6553722630178402959) {
   out_6553722630178402959[0] = 0;
   out_6553722630178402959[1] = 0;
   out_6553722630178402959[2] = 0;
   out_6553722630178402959[3] = 1;
   out_6553722630178402959[4] = 0;
   out_6553722630178402959[5] = 0;
   out_6553722630178402959[6] = 0;
   out_6553722630178402959[7] = 0;
   out_6553722630178402959[8] = 0;
}
void h_29(double *state, double *unused, double *out_2713669049023935060) {
   out_2713669049023935060[0] = state[1];
}
void H_29(double *state, double *unused, double *out_9208026787416331562) {
   out_9208026787416331562[0] = 0;
   out_9208026787416331562[1] = 1;
   out_9208026787416331562[2] = 0;
   out_9208026787416331562[3] = 0;
   out_9208026787416331562[4] = 0;
   out_9208026787416331562[5] = 0;
   out_9208026787416331562[6] = 0;
   out_9208026787416331562[7] = 0;
   out_9208026787416331562[8] = 0;
}
void h_28(double *state, double *unused, double *out_2903392249146601392) {
   out_2903392249146601392[0] = state[0];
}
void H_28(double *state, double *unused, double *out_242039113760678648) {
   out_242039113760678648[0] = 1;
   out_242039113760678648[1] = 0;
   out_242039113760678648[2] = 0;
   out_242039113760678648[3] = 0;
   out_242039113760678648[4] = 0;
   out_242039113760678648[5] = 0;
   out_242039113760678648[6] = 0;
   out_242039113760678648[7] = 0;
   out_242039113760678648[8] = 0;
}
void h_31(double *state, double *unused, double *out_1037265209392646092) {
   out_1037265209392646092[0] = state[8];
}
void H_31(double *state, double *unused, double *out_1842441562364171543) {
   out_1842441562364171543[0] = 0;
   out_1842441562364171543[1] = 0;
   out_1842441562364171543[2] = 0;
   out_1842441562364171543[3] = 0;
   out_1842441562364171543[4] = 0;
   out_1842441562364171543[5] = 0;
   out_1842441562364171543[6] = 0;
   out_1842441562364171543[7] = 0;
   out_1842441562364171543[8] = 1;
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

void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_25, H_25, NULL, in_z, in_R, in_ea, MAHA_THRESH_25);
}
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<2, 3, 0>(in_x, in_P, h_24, H_24, NULL, in_z, in_R, in_ea, MAHA_THRESH_24);
}
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_30, H_30, NULL, in_z, in_R, in_ea, MAHA_THRESH_30);
}
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_26, H_26, NULL, in_z, in_R, in_ea, MAHA_THRESH_26);
}
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_27, H_27, NULL, in_z, in_R, in_ea, MAHA_THRESH_27);
}
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_29, H_29, NULL, in_z, in_R, in_ea, MAHA_THRESH_29);
}
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_28, H_28, NULL, in_z, in_R, in_ea, MAHA_THRESH_28);
}
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_31, H_31, NULL, in_z, in_R, in_ea, MAHA_THRESH_31);
}
void car_err_fun(double *nom_x, double *delta_x, double *out_6520270524238564409) {
  err_fun(nom_x, delta_x, out_6520270524238564409);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_2758862766558849404) {
  inv_err_fun(nom_x, true_x, out_2758862766558849404);
}
void car_H_mod_fun(double *state, double *out_5296862896546188965) {
  H_mod_fun(state, out_5296862896546188965);
}
void car_f_fun(double *state, double dt, double *out_7575844436998076864) {
  f_fun(state,  dt, out_7575844436998076864);
}
void car_F_fun(double *state, double dt, double *out_3130940196321989432) {
  F_fun(state,  dt, out_3130940196321989432);
}
void car_h_25(double *state, double *unused, double *out_5475261038183761856) {
  h_25(state, unused, out_5475261038183761856);
}
void car_H_25(double *state, double *unused, double *out_1811795600487211115) {
  H_25(state, unused, out_1811795600487211115);
}
void car_h_24(double *state, double *unused, double *out_1167918916743986223) {
  h_24(state, unused, out_1167918916743986223);
}
void car_H_24(double *state, double *unused, double *out_4037503384466079677) {
  H_24(state, unused, out_4037503384466079677);
}
void car_h_30(double *state, double *unused, double *out_9112710566437784206) {
  h_30(state, unused, out_9112710566437784206);
}
void car_H_30(double *state, double *unused, double *out_8728485941978827870) {
  H_30(state, unused, out_8728485941978827870);
}
void car_h_26(double *state, double *unused, double *out_7440902935203948705) {
  h_26(state, unused, out_7440902935203948705);
}
void car_H_26(double *state, double *unused, double *out_1929707718386845109) {
  H_26(state, unused, out_1929707718386845109);
}
void car_h_27(double *state, double *unused, double *out_4307517237107620119) {
  h_27(state, unused, out_4307517237107620119);
}
void car_H_27(double *state, double *unused, double *out_6553722630178402959) {
  H_27(state, unused, out_6553722630178402959);
}
void car_h_29(double *state, double *unused, double *out_2713669049023935060) {
  h_29(state, unused, out_2713669049023935060);
}
void car_H_29(double *state, double *unused, double *out_9208026787416331562) {
  H_29(state, unused, out_9208026787416331562);
}
void car_h_28(double *state, double *unused, double *out_2903392249146601392) {
  h_28(state, unused, out_2903392249146601392);
}
void car_H_28(double *state, double *unused, double *out_242039113760678648) {
  H_28(state, unused, out_242039113760678648);
}
void car_h_31(double *state, double *unused, double *out_1037265209392646092) {
  h_31(state, unused, out_1037265209392646092);
}
void car_H_31(double *state, double *unused, double *out_1842441562364171543) {
  H_31(state, unused, out_1842441562364171543);
}
void car_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
void car_set_rotational_inertia(double x) {
  set_rotational_inertia(x);
}
void car_set_center_to_front(double x) {
  set_center_to_front(x);
}
void car_set_center_to_rear(double x) {
  set_center_to_rear(x);
}
void car_set_stiffness_front(double x) {
  set_stiffness_front(x);
}
void car_set_stiffness_rear(double x) {
  set_stiffness_rear(x);
}
}

const EKF car = {
  .name = "car",
  .kinds = { 25, 24, 30, 26, 27, 29, 28, 31 },
  .feature_kinds = {  },
  .f_fun = car_f_fun,
  .F_fun = car_F_fun,
  .err_fun = car_err_fun,
  .inv_err_fun = car_inv_err_fun,
  .H_mod_fun = car_H_mod_fun,
  .predict = car_predict,
  .hs = {
    { 25, car_h_25 },
    { 24, car_h_24 },
    { 30, car_h_30 },
    { 26, car_h_26 },
    { 27, car_h_27 },
    { 29, car_h_29 },
    { 28, car_h_28 },
    { 31, car_h_31 },
  },
  .Hs = {
    { 25, car_H_25 },
    { 24, car_H_24 },
    { 30, car_H_30 },
    { 26, car_H_26 },
    { 27, car_H_27 },
    { 29, car_H_29 },
    { 28, car_H_28 },
    { 31, car_H_31 },
  },
  .updates = {
    { 25, car_update_25 },
    { 24, car_update_24 },
    { 30, car_update_30 },
    { 26, car_update_26 },
    { 27, car_update_27 },
    { 29, car_update_29 },
    { 28, car_update_28 },
    { 31, car_update_31 },
  },
  .Hes = {
  },
  .sets = {
    { "rotational_inertia", car_set_rotational_inertia },
    { "center_to_front", car_set_center_to_front },
    { "center_to_rear", car_set_center_to_rear },
    { "stiffness_front", car_set_stiffness_front },
    { "stiffness_rear", car_set_stiffness_rear },
  },
  .extra_routines = {
  },
};

ekf_lib_init(car)
