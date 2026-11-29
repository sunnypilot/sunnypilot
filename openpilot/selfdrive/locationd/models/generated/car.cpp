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
void err_fun(double *nom_x, double *delta_x, double *out_9180132032645147949) {
   out_9180132032645147949[0] = delta_x[0] + nom_x[0];
   out_9180132032645147949[1] = delta_x[1] + nom_x[1];
   out_9180132032645147949[2] = delta_x[2] + nom_x[2];
   out_9180132032645147949[3] = delta_x[3] + nom_x[3];
   out_9180132032645147949[4] = delta_x[4] + nom_x[4];
   out_9180132032645147949[5] = delta_x[5] + nom_x[5];
   out_9180132032645147949[6] = delta_x[6] + nom_x[6];
   out_9180132032645147949[7] = delta_x[7] + nom_x[7];
   out_9180132032645147949[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_9029416972366639567) {
   out_9029416972366639567[0] = -nom_x[0] + true_x[0];
   out_9029416972366639567[1] = -nom_x[1] + true_x[1];
   out_9029416972366639567[2] = -nom_x[2] + true_x[2];
   out_9029416972366639567[3] = -nom_x[3] + true_x[3];
   out_9029416972366639567[4] = -nom_x[4] + true_x[4];
   out_9029416972366639567[5] = -nom_x[5] + true_x[5];
   out_9029416972366639567[6] = -nom_x[6] + true_x[6];
   out_9029416972366639567[7] = -nom_x[7] + true_x[7];
   out_9029416972366639567[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_5720005763327542572) {
   out_5720005763327542572[0] = 1.0;
   out_5720005763327542572[1] = 0.0;
   out_5720005763327542572[2] = 0.0;
   out_5720005763327542572[3] = 0.0;
   out_5720005763327542572[4] = 0.0;
   out_5720005763327542572[5] = 0.0;
   out_5720005763327542572[6] = 0.0;
   out_5720005763327542572[7] = 0.0;
   out_5720005763327542572[8] = 0.0;
   out_5720005763327542572[9] = 0.0;
   out_5720005763327542572[10] = 1.0;
   out_5720005763327542572[11] = 0.0;
   out_5720005763327542572[12] = 0.0;
   out_5720005763327542572[13] = 0.0;
   out_5720005763327542572[14] = 0.0;
   out_5720005763327542572[15] = 0.0;
   out_5720005763327542572[16] = 0.0;
   out_5720005763327542572[17] = 0.0;
   out_5720005763327542572[18] = 0.0;
   out_5720005763327542572[19] = 0.0;
   out_5720005763327542572[20] = 1.0;
   out_5720005763327542572[21] = 0.0;
   out_5720005763327542572[22] = 0.0;
   out_5720005763327542572[23] = 0.0;
   out_5720005763327542572[24] = 0.0;
   out_5720005763327542572[25] = 0.0;
   out_5720005763327542572[26] = 0.0;
   out_5720005763327542572[27] = 0.0;
   out_5720005763327542572[28] = 0.0;
   out_5720005763327542572[29] = 0.0;
   out_5720005763327542572[30] = 1.0;
   out_5720005763327542572[31] = 0.0;
   out_5720005763327542572[32] = 0.0;
   out_5720005763327542572[33] = 0.0;
   out_5720005763327542572[34] = 0.0;
   out_5720005763327542572[35] = 0.0;
   out_5720005763327542572[36] = 0.0;
   out_5720005763327542572[37] = 0.0;
   out_5720005763327542572[38] = 0.0;
   out_5720005763327542572[39] = 0.0;
   out_5720005763327542572[40] = 1.0;
   out_5720005763327542572[41] = 0.0;
   out_5720005763327542572[42] = 0.0;
   out_5720005763327542572[43] = 0.0;
   out_5720005763327542572[44] = 0.0;
   out_5720005763327542572[45] = 0.0;
   out_5720005763327542572[46] = 0.0;
   out_5720005763327542572[47] = 0.0;
   out_5720005763327542572[48] = 0.0;
   out_5720005763327542572[49] = 0.0;
   out_5720005763327542572[50] = 1.0;
   out_5720005763327542572[51] = 0.0;
   out_5720005763327542572[52] = 0.0;
   out_5720005763327542572[53] = 0.0;
   out_5720005763327542572[54] = 0.0;
   out_5720005763327542572[55] = 0.0;
   out_5720005763327542572[56] = 0.0;
   out_5720005763327542572[57] = 0.0;
   out_5720005763327542572[58] = 0.0;
   out_5720005763327542572[59] = 0.0;
   out_5720005763327542572[60] = 1.0;
   out_5720005763327542572[61] = 0.0;
   out_5720005763327542572[62] = 0.0;
   out_5720005763327542572[63] = 0.0;
   out_5720005763327542572[64] = 0.0;
   out_5720005763327542572[65] = 0.0;
   out_5720005763327542572[66] = 0.0;
   out_5720005763327542572[67] = 0.0;
   out_5720005763327542572[68] = 0.0;
   out_5720005763327542572[69] = 0.0;
   out_5720005763327542572[70] = 1.0;
   out_5720005763327542572[71] = 0.0;
   out_5720005763327542572[72] = 0.0;
   out_5720005763327542572[73] = 0.0;
   out_5720005763327542572[74] = 0.0;
   out_5720005763327542572[75] = 0.0;
   out_5720005763327542572[76] = 0.0;
   out_5720005763327542572[77] = 0.0;
   out_5720005763327542572[78] = 0.0;
   out_5720005763327542572[79] = 0.0;
   out_5720005763327542572[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_2409166504265979832) {
   out_2409166504265979832[0] = state[0];
   out_2409166504265979832[1] = state[1];
   out_2409166504265979832[2] = state[2];
   out_2409166504265979832[3] = state[3];
   out_2409166504265979832[4] = state[4];
   out_2409166504265979832[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_2409166504265979832[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_2409166504265979832[7] = state[7];
   out_2409166504265979832[8] = state[8];
}
void F_fun(double *state, double dt, double *out_7968811254900387004) {
   out_7968811254900387004[0] = 1;
   out_7968811254900387004[1] = 0;
   out_7968811254900387004[2] = 0;
   out_7968811254900387004[3] = 0;
   out_7968811254900387004[4] = 0;
   out_7968811254900387004[5] = 0;
   out_7968811254900387004[6] = 0;
   out_7968811254900387004[7] = 0;
   out_7968811254900387004[8] = 0;
   out_7968811254900387004[9] = 0;
   out_7968811254900387004[10] = 1;
   out_7968811254900387004[11] = 0;
   out_7968811254900387004[12] = 0;
   out_7968811254900387004[13] = 0;
   out_7968811254900387004[14] = 0;
   out_7968811254900387004[15] = 0;
   out_7968811254900387004[16] = 0;
   out_7968811254900387004[17] = 0;
   out_7968811254900387004[18] = 0;
   out_7968811254900387004[19] = 0;
   out_7968811254900387004[20] = 1;
   out_7968811254900387004[21] = 0;
   out_7968811254900387004[22] = 0;
   out_7968811254900387004[23] = 0;
   out_7968811254900387004[24] = 0;
   out_7968811254900387004[25] = 0;
   out_7968811254900387004[26] = 0;
   out_7968811254900387004[27] = 0;
   out_7968811254900387004[28] = 0;
   out_7968811254900387004[29] = 0;
   out_7968811254900387004[30] = 1;
   out_7968811254900387004[31] = 0;
   out_7968811254900387004[32] = 0;
   out_7968811254900387004[33] = 0;
   out_7968811254900387004[34] = 0;
   out_7968811254900387004[35] = 0;
   out_7968811254900387004[36] = 0;
   out_7968811254900387004[37] = 0;
   out_7968811254900387004[38] = 0;
   out_7968811254900387004[39] = 0;
   out_7968811254900387004[40] = 1;
   out_7968811254900387004[41] = 0;
   out_7968811254900387004[42] = 0;
   out_7968811254900387004[43] = 0;
   out_7968811254900387004[44] = 0;
   out_7968811254900387004[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_7968811254900387004[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_7968811254900387004[47] = -dt*stiffness_front*state[0]/state[1];
   out_7968811254900387004[48] = -dt*stiffness_front*state[0]/state[1];
   out_7968811254900387004[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_7968811254900387004[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_7968811254900387004[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_7968811254900387004[52] = dt*stiffness_front*state[0]/state[1];
   out_7968811254900387004[53] = -9.8100000000000005*dt;
   out_7968811254900387004[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_7968811254900387004[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_7968811254900387004[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7968811254900387004[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7968811254900387004[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_7968811254900387004[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_7968811254900387004[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_7968811254900387004[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7968811254900387004[62] = 0;
   out_7968811254900387004[63] = 0;
   out_7968811254900387004[64] = 0;
   out_7968811254900387004[65] = 0;
   out_7968811254900387004[66] = 0;
   out_7968811254900387004[67] = 0;
   out_7968811254900387004[68] = 0;
   out_7968811254900387004[69] = 0;
   out_7968811254900387004[70] = 1;
   out_7968811254900387004[71] = 0;
   out_7968811254900387004[72] = 0;
   out_7968811254900387004[73] = 0;
   out_7968811254900387004[74] = 0;
   out_7968811254900387004[75] = 0;
   out_7968811254900387004[76] = 0;
   out_7968811254900387004[77] = 0;
   out_7968811254900387004[78] = 0;
   out_7968811254900387004[79] = 0;
   out_7968811254900387004[80] = 1;
}
void h_25(double *state, double *unused, double *out_9142930009688978774) {
   out_9142930009688978774[0] = state[6];
}
void H_25(double *state, double *unused, double *out_3473182462584694665) {
   out_3473182462584694665[0] = 0;
   out_3473182462584694665[1] = 0;
   out_3473182462584694665[2] = 0;
   out_3473182462584694665[3] = 0;
   out_3473182462584694665[4] = 0;
   out_3473182462584694665[5] = 0;
   out_3473182462584694665[6] = 1;
   out_3473182462584694665[7] = 0;
   out_3473182462584694665[8] = 0;
}
void h_24(double *state, double *unused, double *out_4954064138421611203) {
   out_4954064138421611203[0] = state[4];
   out_4954064138421611203[1] = state[5];
}
void H_24(double *state, double *unused, double *out_8219691789551203699) {
   out_8219691789551203699[0] = 0;
   out_8219691789551203699[1] = 0;
   out_8219691789551203699[2] = 0;
   out_8219691789551203699[3] = 0;
   out_8219691789551203699[4] = 1;
   out_8219691789551203699[5] = 0;
   out_8219691789551203699[6] = 0;
   out_8219691789551203699[7] = 0;
   out_8219691789551203699[8] = 0;
   out_8219691789551203699[9] = 0;
   out_8219691789551203699[10] = 0;
   out_8219691789551203699[11] = 0;
   out_8219691789551203699[12] = 0;
   out_8219691789551203699[13] = 0;
   out_8219691789551203699[14] = 1;
   out_8219691789551203699[15] = 0;
   out_8219691789551203699[16] = 0;
   out_8219691789551203699[17] = 0;
}
void h_30(double *state, double *unused, double *out_4297688729575588385) {
   out_4297688729575588385[0] = state[4];
}
void H_30(double *state, double *unused, double *out_954849504077446038) {
   out_954849504077446038[0] = 0;
   out_954849504077446038[1] = 0;
   out_954849504077446038[2] = 0;
   out_954849504077446038[3] = 0;
   out_954849504077446038[4] = 1;
   out_954849504077446038[5] = 0;
   out_954849504077446038[6] = 0;
   out_954849504077446038[7] = 0;
   out_954849504077446038[8] = 0;
}
void h_26(double *state, double *unused, double *out_4498620734690408755) {
   out_4498620734690408755[0] = state[7];
}
void H_26(double *state, double *unused, double *out_7214685781458750889) {
   out_7214685781458750889[0] = 0;
   out_7214685781458750889[1] = 0;
   out_7214685781458750889[2] = 0;
   out_7214685781458750889[3] = 0;
   out_7214685781458750889[4] = 0;
   out_7214685781458750889[5] = 0;
   out_7214685781458750889[6] = 0;
   out_7214685781458750889[7] = 1;
   out_7214685781458750889[8] = 0;
}
void h_27(double *state, double *unused, double *out_5085600116619797568) {
   out_5085600116619797568[0] = state[3];
}
void H_27(double *state, double *unused, double *out_1268744567106497179) {
   out_1268744567106497179[0] = 0;
   out_1268744567106497179[1] = 0;
   out_1268744567106497179[2] = 0;
   out_1268744567106497179[3] = 1;
   out_1268744567106497179[4] = 0;
   out_1268744567106497179[5] = 0;
   out_1268744567106497179[6] = 0;
   out_1268744567106497179[7] = 0;
   out_1268744567106497179[8] = 0;
}
void h_29(double *state, double *unused, double *out_3354178876673925950) {
   out_3354178876673925950[0] = state[1];
}
void H_29(double *state, double *unused, double *out_444618159763053854) {
   out_444618159763053854[0] = 0;
   out_444618159763053854[1] = 1;
   out_444618159763053854[2] = 0;
   out_444618159763053854[3] = 0;
   out_444618159763053854[4] = 0;
   out_444618159763053854[5] = 0;
   out_444618159763053854[6] = 0;
   out_444618159763053854[7] = 0;
   out_444618159763053854[8] = 0;
}
void h_28(double *state, double *unused, double *out_7718414086008797213) {
   out_7718414086008797213[0] = state[0];
}
void H_28(double *state, double *unused, double *out_5527017176832584428) {
   out_5527017176832584428[0] = 1;
   out_5527017176832584428[1] = 0;
   out_5527017176832584428[2] = 0;
   out_5527017176832584428[3] = 0;
   out_5527017176832584428[4] = 0;
   out_5527017176832584428[5] = 0;
   out_5527017176832584428[6] = 0;
   out_5527017176832584428[7] = 0;
   out_5527017176832584428[8] = 0;
}
void h_31(double *state, double *unused, double *out_7847192105779624364) {
   out_7847192105779624364[0] = state[8];
}
void H_31(double *state, double *unused, double *out_7840893883692102365) {
   out_7840893883692102365[0] = 0;
   out_7840893883692102365[1] = 0;
   out_7840893883692102365[2] = 0;
   out_7840893883692102365[3] = 0;
   out_7840893883692102365[4] = 0;
   out_7840893883692102365[5] = 0;
   out_7840893883692102365[6] = 0;
   out_7840893883692102365[7] = 0;
   out_7840893883692102365[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_9180132032645147949) {
  err_fun(nom_x, delta_x, out_9180132032645147949);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_9029416972366639567) {
  inv_err_fun(nom_x, true_x, out_9029416972366639567);
}
void car_H_mod_fun(double *state, double *out_5720005763327542572) {
  H_mod_fun(state, out_5720005763327542572);
}
void car_f_fun(double *state, double dt, double *out_2409166504265979832) {
  f_fun(state,  dt, out_2409166504265979832);
}
void car_F_fun(double *state, double dt, double *out_7968811254900387004) {
  F_fun(state,  dt, out_7968811254900387004);
}
void car_h_25(double *state, double *unused, double *out_9142930009688978774) {
  h_25(state, unused, out_9142930009688978774);
}
void car_H_25(double *state, double *unused, double *out_3473182462584694665) {
  H_25(state, unused, out_3473182462584694665);
}
void car_h_24(double *state, double *unused, double *out_4954064138421611203) {
  h_24(state, unused, out_4954064138421611203);
}
void car_H_24(double *state, double *unused, double *out_8219691789551203699) {
  H_24(state, unused, out_8219691789551203699);
}
void car_h_30(double *state, double *unused, double *out_4297688729575588385) {
  h_30(state, unused, out_4297688729575588385);
}
void car_H_30(double *state, double *unused, double *out_954849504077446038) {
  H_30(state, unused, out_954849504077446038);
}
void car_h_26(double *state, double *unused, double *out_4498620734690408755) {
  h_26(state, unused, out_4498620734690408755);
}
void car_H_26(double *state, double *unused, double *out_7214685781458750889) {
  H_26(state, unused, out_7214685781458750889);
}
void car_h_27(double *state, double *unused, double *out_5085600116619797568) {
  h_27(state, unused, out_5085600116619797568);
}
void car_H_27(double *state, double *unused, double *out_1268744567106497179) {
  H_27(state, unused, out_1268744567106497179);
}
void car_h_29(double *state, double *unused, double *out_3354178876673925950) {
  h_29(state, unused, out_3354178876673925950);
}
void car_H_29(double *state, double *unused, double *out_444618159763053854) {
  H_29(state, unused, out_444618159763053854);
}
void car_h_28(double *state, double *unused, double *out_7718414086008797213) {
  h_28(state, unused, out_7718414086008797213);
}
void car_H_28(double *state, double *unused, double *out_5527017176832584428) {
  H_28(state, unused, out_5527017176832584428);
}
void car_h_31(double *state, double *unused, double *out_7847192105779624364) {
  h_31(state, unused, out_7847192105779624364);
}
void car_H_31(double *state, double *unused, double *out_7840893883692102365) {
  H_31(state, unused, out_7840893883692102365);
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
