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
void err_fun(double *nom_x, double *delta_x, double *out_4670197196690190684) {
   out_4670197196690190684[0] = delta_x[0] + nom_x[0];
   out_4670197196690190684[1] = delta_x[1] + nom_x[1];
   out_4670197196690190684[2] = delta_x[2] + nom_x[2];
   out_4670197196690190684[3] = delta_x[3] + nom_x[3];
   out_4670197196690190684[4] = delta_x[4] + nom_x[4];
   out_4670197196690190684[5] = delta_x[5] + nom_x[5];
   out_4670197196690190684[6] = delta_x[6] + nom_x[6];
   out_4670197196690190684[7] = delta_x[7] + nom_x[7];
   out_4670197196690190684[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_6926925458705629275) {
   out_6926925458705629275[0] = -nom_x[0] + true_x[0];
   out_6926925458705629275[1] = -nom_x[1] + true_x[1];
   out_6926925458705629275[2] = -nom_x[2] + true_x[2];
   out_6926925458705629275[3] = -nom_x[3] + true_x[3];
   out_6926925458705629275[4] = -nom_x[4] + true_x[4];
   out_6926925458705629275[5] = -nom_x[5] + true_x[5];
   out_6926925458705629275[6] = -nom_x[6] + true_x[6];
   out_6926925458705629275[7] = -nom_x[7] + true_x[7];
   out_6926925458705629275[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_8624910601652315426) {
   out_8624910601652315426[0] = 1.0;
   out_8624910601652315426[1] = 0.0;
   out_8624910601652315426[2] = 0.0;
   out_8624910601652315426[3] = 0.0;
   out_8624910601652315426[4] = 0.0;
   out_8624910601652315426[5] = 0.0;
   out_8624910601652315426[6] = 0.0;
   out_8624910601652315426[7] = 0.0;
   out_8624910601652315426[8] = 0.0;
   out_8624910601652315426[9] = 0.0;
   out_8624910601652315426[10] = 1.0;
   out_8624910601652315426[11] = 0.0;
   out_8624910601652315426[12] = 0.0;
   out_8624910601652315426[13] = 0.0;
   out_8624910601652315426[14] = 0.0;
   out_8624910601652315426[15] = 0.0;
   out_8624910601652315426[16] = 0.0;
   out_8624910601652315426[17] = 0.0;
   out_8624910601652315426[18] = 0.0;
   out_8624910601652315426[19] = 0.0;
   out_8624910601652315426[20] = 1.0;
   out_8624910601652315426[21] = 0.0;
   out_8624910601652315426[22] = 0.0;
   out_8624910601652315426[23] = 0.0;
   out_8624910601652315426[24] = 0.0;
   out_8624910601652315426[25] = 0.0;
   out_8624910601652315426[26] = 0.0;
   out_8624910601652315426[27] = 0.0;
   out_8624910601652315426[28] = 0.0;
   out_8624910601652315426[29] = 0.0;
   out_8624910601652315426[30] = 1.0;
   out_8624910601652315426[31] = 0.0;
   out_8624910601652315426[32] = 0.0;
   out_8624910601652315426[33] = 0.0;
   out_8624910601652315426[34] = 0.0;
   out_8624910601652315426[35] = 0.0;
   out_8624910601652315426[36] = 0.0;
   out_8624910601652315426[37] = 0.0;
   out_8624910601652315426[38] = 0.0;
   out_8624910601652315426[39] = 0.0;
   out_8624910601652315426[40] = 1.0;
   out_8624910601652315426[41] = 0.0;
   out_8624910601652315426[42] = 0.0;
   out_8624910601652315426[43] = 0.0;
   out_8624910601652315426[44] = 0.0;
   out_8624910601652315426[45] = 0.0;
   out_8624910601652315426[46] = 0.0;
   out_8624910601652315426[47] = 0.0;
   out_8624910601652315426[48] = 0.0;
   out_8624910601652315426[49] = 0.0;
   out_8624910601652315426[50] = 1.0;
   out_8624910601652315426[51] = 0.0;
   out_8624910601652315426[52] = 0.0;
   out_8624910601652315426[53] = 0.0;
   out_8624910601652315426[54] = 0.0;
   out_8624910601652315426[55] = 0.0;
   out_8624910601652315426[56] = 0.0;
   out_8624910601652315426[57] = 0.0;
   out_8624910601652315426[58] = 0.0;
   out_8624910601652315426[59] = 0.0;
   out_8624910601652315426[60] = 1.0;
   out_8624910601652315426[61] = 0.0;
   out_8624910601652315426[62] = 0.0;
   out_8624910601652315426[63] = 0.0;
   out_8624910601652315426[64] = 0.0;
   out_8624910601652315426[65] = 0.0;
   out_8624910601652315426[66] = 0.0;
   out_8624910601652315426[67] = 0.0;
   out_8624910601652315426[68] = 0.0;
   out_8624910601652315426[69] = 0.0;
   out_8624910601652315426[70] = 1.0;
   out_8624910601652315426[71] = 0.0;
   out_8624910601652315426[72] = 0.0;
   out_8624910601652315426[73] = 0.0;
   out_8624910601652315426[74] = 0.0;
   out_8624910601652315426[75] = 0.0;
   out_8624910601652315426[76] = 0.0;
   out_8624910601652315426[77] = 0.0;
   out_8624910601652315426[78] = 0.0;
   out_8624910601652315426[79] = 0.0;
   out_8624910601652315426[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_7187170936995400167) {
   out_7187170936995400167[0] = state[0];
   out_7187170936995400167[1] = state[1];
   out_7187170936995400167[2] = state[2];
   out_7187170936995400167[3] = state[3];
   out_7187170936995400167[4] = state[4];
   out_7187170936995400167[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_7187170936995400167[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_7187170936995400167[7] = state[7];
   out_7187170936995400167[8] = state[8];
}
void F_fun(double *state, double dt, double *out_4626134159231302418) {
   out_4626134159231302418[0] = 1;
   out_4626134159231302418[1] = 0;
   out_4626134159231302418[2] = 0;
   out_4626134159231302418[3] = 0;
   out_4626134159231302418[4] = 0;
   out_4626134159231302418[5] = 0;
   out_4626134159231302418[6] = 0;
   out_4626134159231302418[7] = 0;
   out_4626134159231302418[8] = 0;
   out_4626134159231302418[9] = 0;
   out_4626134159231302418[10] = 1;
   out_4626134159231302418[11] = 0;
   out_4626134159231302418[12] = 0;
   out_4626134159231302418[13] = 0;
   out_4626134159231302418[14] = 0;
   out_4626134159231302418[15] = 0;
   out_4626134159231302418[16] = 0;
   out_4626134159231302418[17] = 0;
   out_4626134159231302418[18] = 0;
   out_4626134159231302418[19] = 0;
   out_4626134159231302418[20] = 1;
   out_4626134159231302418[21] = 0;
   out_4626134159231302418[22] = 0;
   out_4626134159231302418[23] = 0;
   out_4626134159231302418[24] = 0;
   out_4626134159231302418[25] = 0;
   out_4626134159231302418[26] = 0;
   out_4626134159231302418[27] = 0;
   out_4626134159231302418[28] = 0;
   out_4626134159231302418[29] = 0;
   out_4626134159231302418[30] = 1;
   out_4626134159231302418[31] = 0;
   out_4626134159231302418[32] = 0;
   out_4626134159231302418[33] = 0;
   out_4626134159231302418[34] = 0;
   out_4626134159231302418[35] = 0;
   out_4626134159231302418[36] = 0;
   out_4626134159231302418[37] = 0;
   out_4626134159231302418[38] = 0;
   out_4626134159231302418[39] = 0;
   out_4626134159231302418[40] = 1;
   out_4626134159231302418[41] = 0;
   out_4626134159231302418[42] = 0;
   out_4626134159231302418[43] = 0;
   out_4626134159231302418[44] = 0;
   out_4626134159231302418[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_4626134159231302418[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_4626134159231302418[47] = -dt*stiffness_front*state[0]/state[1];
   out_4626134159231302418[48] = -dt*stiffness_front*state[0]/state[1];
   out_4626134159231302418[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_4626134159231302418[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_4626134159231302418[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_4626134159231302418[52] = dt*stiffness_front*state[0]/state[1];
   out_4626134159231302418[53] = -9.8100000000000005*dt;
   out_4626134159231302418[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_4626134159231302418[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_4626134159231302418[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4626134159231302418[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4626134159231302418[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_4626134159231302418[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_4626134159231302418[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_4626134159231302418[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4626134159231302418[62] = 0;
   out_4626134159231302418[63] = 0;
   out_4626134159231302418[64] = 0;
   out_4626134159231302418[65] = 0;
   out_4626134159231302418[66] = 0;
   out_4626134159231302418[67] = 0;
   out_4626134159231302418[68] = 0;
   out_4626134159231302418[69] = 0;
   out_4626134159231302418[70] = 1;
   out_4626134159231302418[71] = 0;
   out_4626134159231302418[72] = 0;
   out_4626134159231302418[73] = 0;
   out_4626134159231302418[74] = 0;
   out_4626134159231302418[75] = 0;
   out_4626134159231302418[76] = 0;
   out_4626134159231302418[77] = 0;
   out_4626134159231302418[78] = 0;
   out_4626134159231302418[79] = 0;
   out_4626134159231302418[80] = 1;
}
void h_25(double *state, double *unused, double *out_8531595165030915007) {
   out_8531595165030915007[0] = state[6];
}
void H_25(double *state, double *unused, double *out_2528002235045940810) {
   out_2528002235045940810[0] = 0;
   out_2528002235045940810[1] = 0;
   out_2528002235045940810[2] = 0;
   out_2528002235045940810[3] = 0;
   out_2528002235045940810[4] = 0;
   out_2528002235045940810[5] = 0;
   out_2528002235045940810[6] = 1;
   out_2528002235045940810[7] = 0;
   out_2528002235045940810[8] = 0;
}
void h_24(double *state, double *unused, double *out_2868619886261146685) {
   out_2868619886261146685[0] = state[4];
   out_2868619886261146685[1] = state[5];
}
void H_24(double *state, double *unused, double *out_6085927833848263946) {
   out_6085927833848263946[0] = 0;
   out_6085927833848263946[1] = 0;
   out_6085927833848263946[2] = 0;
   out_6085927833848263946[3] = 0;
   out_6085927833848263946[4] = 1;
   out_6085927833848263946[5] = 0;
   out_6085927833848263946[6] = 0;
   out_6085927833848263946[7] = 0;
   out_6085927833848263946[8] = 0;
   out_6085927833848263946[9] = 0;
   out_6085927833848263946[10] = 0;
   out_6085927833848263946[11] = 0;
   out_6085927833848263946[12] = 0;
   out_6085927833848263946[13] = 0;
   out_6085927833848263946[14] = 1;
   out_6085927833848263946[15] = 0;
   out_6085927833848263946[16] = 0;
   out_6085927833848263946[17] = 0;
}
void h_30(double *state, double *unused, double *out_6277699380424614259) {
   out_6277699380424614259[0] = state[4];
}
void H_30(double *state, double *unused, double *out_5046335193553189437) {
   out_5046335193553189437[0] = 0;
   out_5046335193553189437[1] = 0;
   out_5046335193553189437[2] = 0;
   out_5046335193553189437[3] = 0;
   out_5046335193553189437[4] = 1;
   out_5046335193553189437[5] = 0;
   out_5046335193553189437[6] = 0;
   out_5046335193553189437[7] = 0;
   out_5046335193553189437[8] = 0;
}
void h_26(double *state, double *unused, double *out_3240913328980281574) {
   out_3240913328980281574[0] = state[7];
}
void H_26(double *state, double *unused, double *out_1213501083828115414) {
   out_1213501083828115414[0] = 0;
   out_1213501083828115414[1] = 0;
   out_1213501083828115414[2] = 0;
   out_1213501083828115414[3] = 0;
   out_1213501083828115414[4] = 0;
   out_1213501083828115414[5] = 0;
   out_1213501083828115414[6] = 0;
   out_1213501083828115414[7] = 1;
   out_1213501083828115414[8] = 0;
}
void h_27(double *state, double *unused, double *out_7588085312129252572) {
   out_7588085312129252572[0] = state[3];
}
void H_27(double *state, double *unused, double *out_2871571881752764526) {
   out_2871571881752764526[0] = 0;
   out_2871571881752764526[1] = 0;
   out_2871571881752764526[2] = 0;
   out_2871571881752764526[3] = 1;
   out_2871571881752764526[4] = 0;
   out_2871571881752764526[5] = 0;
   out_2871571881752764526[6] = 0;
   out_2871571881752764526[7] = 0;
   out_2871571881752764526[8] = 0;
}
void h_29(double *state, double *unused, double *out_1276026112763768614) {
   out_1276026112763768614[0] = state[1];
}
void H_29(double *state, double *unused, double *out_5556566537867581621) {
   out_5556566537867581621[0] = 0;
   out_5556566537867581621[1] = 1;
   out_5556566537867581621[2] = 0;
   out_5556566537867581621[3] = 0;
   out_5556566537867581621[4] = 0;
   out_5556566537867581621[5] = 0;
   out_5556566537867581621[6] = 0;
   out_5556566537867581621[7] = 0;
   out_5556566537867581621[8] = 0;
}
void h_28(double *state, double *unused, double *out_152941877700551759) {
   out_152941877700551759[0] = state[0];
}
void H_28(double *state, double *unused, double *out_474167520798051047) {
   out_474167520798051047[0] = 1;
   out_474167520798051047[1] = 0;
   out_474167520798051047[2] = 0;
   out_474167520798051047[3] = 0;
   out_474167520798051047[4] = 0;
   out_474167520798051047[5] = 0;
   out_474167520798051047[6] = 0;
   out_474167520798051047[7] = 0;
   out_474167520798051047[8] = 0;
}
void h_31(double *state, double *unused, double *out_8256401102746409118) {
   out_8256401102746409118[0] = state[8];
}
void H_31(double *state, double *unused, double *out_1839709186061466890) {
   out_1839709186061466890[0] = 0;
   out_1839709186061466890[1] = 0;
   out_1839709186061466890[2] = 0;
   out_1839709186061466890[3] = 0;
   out_1839709186061466890[4] = 0;
   out_1839709186061466890[5] = 0;
   out_1839709186061466890[6] = 0;
   out_1839709186061466890[7] = 0;
   out_1839709186061466890[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_4670197196690190684) {
  err_fun(nom_x, delta_x, out_4670197196690190684);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_6926925458705629275) {
  inv_err_fun(nom_x, true_x, out_6926925458705629275);
}
void car_H_mod_fun(double *state, double *out_8624910601652315426) {
  H_mod_fun(state, out_8624910601652315426);
}
void car_f_fun(double *state, double dt, double *out_7187170936995400167) {
  f_fun(state,  dt, out_7187170936995400167);
}
void car_F_fun(double *state, double dt, double *out_4626134159231302418) {
  F_fun(state,  dt, out_4626134159231302418);
}
void car_h_25(double *state, double *unused, double *out_8531595165030915007) {
  h_25(state, unused, out_8531595165030915007);
}
void car_H_25(double *state, double *unused, double *out_2528002235045940810) {
  H_25(state, unused, out_2528002235045940810);
}
void car_h_24(double *state, double *unused, double *out_2868619886261146685) {
  h_24(state, unused, out_2868619886261146685);
}
void car_H_24(double *state, double *unused, double *out_6085927833848263946) {
  H_24(state, unused, out_6085927833848263946);
}
void car_h_30(double *state, double *unused, double *out_6277699380424614259) {
  h_30(state, unused, out_6277699380424614259);
}
void car_H_30(double *state, double *unused, double *out_5046335193553189437) {
  H_30(state, unused, out_5046335193553189437);
}
void car_h_26(double *state, double *unused, double *out_3240913328980281574) {
  h_26(state, unused, out_3240913328980281574);
}
void car_H_26(double *state, double *unused, double *out_1213501083828115414) {
  H_26(state, unused, out_1213501083828115414);
}
void car_h_27(double *state, double *unused, double *out_7588085312129252572) {
  h_27(state, unused, out_7588085312129252572);
}
void car_H_27(double *state, double *unused, double *out_2871571881752764526) {
  H_27(state, unused, out_2871571881752764526);
}
void car_h_29(double *state, double *unused, double *out_1276026112763768614) {
  h_29(state, unused, out_1276026112763768614);
}
void car_H_29(double *state, double *unused, double *out_5556566537867581621) {
  H_29(state, unused, out_5556566537867581621);
}
void car_h_28(double *state, double *unused, double *out_152941877700551759) {
  h_28(state, unused, out_152941877700551759);
}
void car_H_28(double *state, double *unused, double *out_474167520798051047) {
  H_28(state, unused, out_474167520798051047);
}
void car_h_31(double *state, double *unused, double *out_8256401102746409118) {
  h_31(state, unused, out_8256401102746409118);
}
void car_H_31(double *state, double *unused, double *out_1839709186061466890) {
  H_31(state, unused, out_1839709186061466890);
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
