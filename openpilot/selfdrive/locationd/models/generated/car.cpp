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
void err_fun(double *nom_x, double *delta_x, double *out_6026569597240000968) {
   out_6026569597240000968[0] = delta_x[0] + nom_x[0];
   out_6026569597240000968[1] = delta_x[1] + nom_x[1];
   out_6026569597240000968[2] = delta_x[2] + nom_x[2];
   out_6026569597240000968[3] = delta_x[3] + nom_x[3];
   out_6026569597240000968[4] = delta_x[4] + nom_x[4];
   out_6026569597240000968[5] = delta_x[5] + nom_x[5];
   out_6026569597240000968[6] = delta_x[6] + nom_x[6];
   out_6026569597240000968[7] = delta_x[7] + nom_x[7];
   out_6026569597240000968[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_5832300711159177108) {
   out_5832300711159177108[0] = -nom_x[0] + true_x[0];
   out_5832300711159177108[1] = -nom_x[1] + true_x[1];
   out_5832300711159177108[2] = -nom_x[2] + true_x[2];
   out_5832300711159177108[3] = -nom_x[3] + true_x[3];
   out_5832300711159177108[4] = -nom_x[4] + true_x[4];
   out_5832300711159177108[5] = -nom_x[5] + true_x[5];
   out_5832300711159177108[6] = -nom_x[6] + true_x[6];
   out_5832300711159177108[7] = -nom_x[7] + true_x[7];
   out_5832300711159177108[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_2323102714426253726) {
   out_2323102714426253726[0] = 1.0;
   out_2323102714426253726[1] = 0.0;
   out_2323102714426253726[2] = 0.0;
   out_2323102714426253726[3] = 0.0;
   out_2323102714426253726[4] = 0.0;
   out_2323102714426253726[5] = 0.0;
   out_2323102714426253726[6] = 0.0;
   out_2323102714426253726[7] = 0.0;
   out_2323102714426253726[8] = 0.0;
   out_2323102714426253726[9] = 0.0;
   out_2323102714426253726[10] = 1.0;
   out_2323102714426253726[11] = 0.0;
   out_2323102714426253726[12] = 0.0;
   out_2323102714426253726[13] = 0.0;
   out_2323102714426253726[14] = 0.0;
   out_2323102714426253726[15] = 0.0;
   out_2323102714426253726[16] = 0.0;
   out_2323102714426253726[17] = 0.0;
   out_2323102714426253726[18] = 0.0;
   out_2323102714426253726[19] = 0.0;
   out_2323102714426253726[20] = 1.0;
   out_2323102714426253726[21] = 0.0;
   out_2323102714426253726[22] = 0.0;
   out_2323102714426253726[23] = 0.0;
   out_2323102714426253726[24] = 0.0;
   out_2323102714426253726[25] = 0.0;
   out_2323102714426253726[26] = 0.0;
   out_2323102714426253726[27] = 0.0;
   out_2323102714426253726[28] = 0.0;
   out_2323102714426253726[29] = 0.0;
   out_2323102714426253726[30] = 1.0;
   out_2323102714426253726[31] = 0.0;
   out_2323102714426253726[32] = 0.0;
   out_2323102714426253726[33] = 0.0;
   out_2323102714426253726[34] = 0.0;
   out_2323102714426253726[35] = 0.0;
   out_2323102714426253726[36] = 0.0;
   out_2323102714426253726[37] = 0.0;
   out_2323102714426253726[38] = 0.0;
   out_2323102714426253726[39] = 0.0;
   out_2323102714426253726[40] = 1.0;
   out_2323102714426253726[41] = 0.0;
   out_2323102714426253726[42] = 0.0;
   out_2323102714426253726[43] = 0.0;
   out_2323102714426253726[44] = 0.0;
   out_2323102714426253726[45] = 0.0;
   out_2323102714426253726[46] = 0.0;
   out_2323102714426253726[47] = 0.0;
   out_2323102714426253726[48] = 0.0;
   out_2323102714426253726[49] = 0.0;
   out_2323102714426253726[50] = 1.0;
   out_2323102714426253726[51] = 0.0;
   out_2323102714426253726[52] = 0.0;
   out_2323102714426253726[53] = 0.0;
   out_2323102714426253726[54] = 0.0;
   out_2323102714426253726[55] = 0.0;
   out_2323102714426253726[56] = 0.0;
   out_2323102714426253726[57] = 0.0;
   out_2323102714426253726[58] = 0.0;
   out_2323102714426253726[59] = 0.0;
   out_2323102714426253726[60] = 1.0;
   out_2323102714426253726[61] = 0.0;
   out_2323102714426253726[62] = 0.0;
   out_2323102714426253726[63] = 0.0;
   out_2323102714426253726[64] = 0.0;
   out_2323102714426253726[65] = 0.0;
   out_2323102714426253726[66] = 0.0;
   out_2323102714426253726[67] = 0.0;
   out_2323102714426253726[68] = 0.0;
   out_2323102714426253726[69] = 0.0;
   out_2323102714426253726[70] = 1.0;
   out_2323102714426253726[71] = 0.0;
   out_2323102714426253726[72] = 0.0;
   out_2323102714426253726[73] = 0.0;
   out_2323102714426253726[74] = 0.0;
   out_2323102714426253726[75] = 0.0;
   out_2323102714426253726[76] = 0.0;
   out_2323102714426253726[77] = 0.0;
   out_2323102714426253726[78] = 0.0;
   out_2323102714426253726[79] = 0.0;
   out_2323102714426253726[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_2147009431094175261) {
   out_2147009431094175261[0] = state[0];
   out_2147009431094175261[1] = state[1];
   out_2147009431094175261[2] = state[2];
   out_2147009431094175261[3] = state[3];
   out_2147009431094175261[4] = state[4];
   out_2147009431094175261[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_2147009431094175261[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_2147009431094175261[7] = state[7];
   out_2147009431094175261[8] = state[8];
}
void F_fun(double *state, double dt, double *out_4545076970698607675) {
   out_4545076970698607675[0] = 1;
   out_4545076970698607675[1] = 0;
   out_4545076970698607675[2] = 0;
   out_4545076970698607675[3] = 0;
   out_4545076970698607675[4] = 0;
   out_4545076970698607675[5] = 0;
   out_4545076970698607675[6] = 0;
   out_4545076970698607675[7] = 0;
   out_4545076970698607675[8] = 0;
   out_4545076970698607675[9] = 0;
   out_4545076970698607675[10] = 1;
   out_4545076970698607675[11] = 0;
   out_4545076970698607675[12] = 0;
   out_4545076970698607675[13] = 0;
   out_4545076970698607675[14] = 0;
   out_4545076970698607675[15] = 0;
   out_4545076970698607675[16] = 0;
   out_4545076970698607675[17] = 0;
   out_4545076970698607675[18] = 0;
   out_4545076970698607675[19] = 0;
   out_4545076970698607675[20] = 1;
   out_4545076970698607675[21] = 0;
   out_4545076970698607675[22] = 0;
   out_4545076970698607675[23] = 0;
   out_4545076970698607675[24] = 0;
   out_4545076970698607675[25] = 0;
   out_4545076970698607675[26] = 0;
   out_4545076970698607675[27] = 0;
   out_4545076970698607675[28] = 0;
   out_4545076970698607675[29] = 0;
   out_4545076970698607675[30] = 1;
   out_4545076970698607675[31] = 0;
   out_4545076970698607675[32] = 0;
   out_4545076970698607675[33] = 0;
   out_4545076970698607675[34] = 0;
   out_4545076970698607675[35] = 0;
   out_4545076970698607675[36] = 0;
   out_4545076970698607675[37] = 0;
   out_4545076970698607675[38] = 0;
   out_4545076970698607675[39] = 0;
   out_4545076970698607675[40] = 1;
   out_4545076970698607675[41] = 0;
   out_4545076970698607675[42] = 0;
   out_4545076970698607675[43] = 0;
   out_4545076970698607675[44] = 0;
   out_4545076970698607675[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_4545076970698607675[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_4545076970698607675[47] = -dt*stiffness_front*state[0]/state[1];
   out_4545076970698607675[48] = -dt*stiffness_front*state[0]/state[1];
   out_4545076970698607675[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_4545076970698607675[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_4545076970698607675[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_4545076970698607675[52] = dt*stiffness_front*state[0]/state[1];
   out_4545076970698607675[53] = -9.8100000000000005*dt;
   out_4545076970698607675[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_4545076970698607675[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_4545076970698607675[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4545076970698607675[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4545076970698607675[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_4545076970698607675[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_4545076970698607675[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_4545076970698607675[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4545076970698607675[62] = 0;
   out_4545076970698607675[63] = 0;
   out_4545076970698607675[64] = 0;
   out_4545076970698607675[65] = 0;
   out_4545076970698607675[66] = 0;
   out_4545076970698607675[67] = 0;
   out_4545076970698607675[68] = 0;
   out_4545076970698607675[69] = 0;
   out_4545076970698607675[70] = 1;
   out_4545076970698607675[71] = 0;
   out_4545076970698607675[72] = 0;
   out_4545076970698607675[73] = 0;
   out_4545076970698607675[74] = 0;
   out_4545076970698607675[75] = 0;
   out_4545076970698607675[76] = 0;
   out_4545076970698607675[77] = 0;
   out_4545076970698607675[78] = 0;
   out_4545076970698607675[79] = 0;
   out_4545076970698607675[80] = 1;
}
void h_25(double *state, double *unused, double *out_4023203243253698317) {
   out_4023203243253698317[0] = state[6];
}
void H_25(double *state, double *unused, double *out_3272223636454735935) {
   out_3272223636454735935[0] = 0;
   out_3272223636454735935[1] = 0;
   out_3272223636454735935[2] = 0;
   out_3272223636454735935[3] = 0;
   out_3272223636454735935[4] = 0;
   out_3272223636454735935[5] = 0;
   out_3272223636454735935[6] = 1;
   out_3272223636454735935[7] = 0;
   out_3272223636454735935[8] = 0;
}
void h_24(double *state, double *unused, double *out_2436480039536073458) {
   out_2436480039536073458[0] = state[4];
   out_2436480039536073458[1] = state[5];
}
void H_24(double *state, double *unused, double *out_6830149235257059071) {
   out_6830149235257059071[0] = 0;
   out_6830149235257059071[1] = 0;
   out_6830149235257059071[2] = 0;
   out_6830149235257059071[3] = 0;
   out_6830149235257059071[4] = 1;
   out_6830149235257059071[5] = 0;
   out_6830149235257059071[6] = 0;
   out_6830149235257059071[7] = 0;
   out_6830149235257059071[8] = 0;
   out_6830149235257059071[9] = 0;
   out_6830149235257059071[10] = 0;
   out_6830149235257059071[11] = 0;
   out_6830149235257059071[12] = 0;
   out_6830149235257059071[13] = 0;
   out_6830149235257059071[14] = 1;
   out_6830149235257059071[15] = 0;
   out_6830149235257059071[16] = 0;
   out_6830149235257059071[17] = 0;
}
void h_30(double *state, double *unused, double *out_6542268179701804114) {
   out_6542268179701804114[0] = state[4];
}
void H_30(double *state, double *unused, double *out_3142884689311495865) {
   out_3142884689311495865[0] = 0;
   out_3142884689311495865[1] = 0;
   out_3142884689311495865[2] = 0;
   out_3142884689311495865[3] = 0;
   out_3142884689311495865[4] = 1;
   out_3142884689311495865[5] = 0;
   out_3142884689311495865[6] = 0;
   out_3142884689311495865[7] = 0;
   out_3142884689311495865[8] = 0;
}
void h_26(double *state, double *unused, double *out_5598758326800141679) {
   out_5598758326800141679[0] = state[7];
}
void H_26(double *state, double *unused, double *out_469279682419320289) {
   out_469279682419320289[0] = 0;
   out_469279682419320289[1] = 0;
   out_469279682419320289[2] = 0;
   out_469279682419320289[3] = 0;
   out_469279682419320289[4] = 0;
   out_469279682419320289[5] = 0;
   out_469279682419320289[6] = 0;
   out_469279682419320289[7] = 1;
   out_469279682419320289[8] = 0;
}
void h_27(double *state, double *unused, double *out_9024876510914543962) {
   out_9024876510914543962[0] = state[3];
}
void H_27(double *state, double *unused, double *out_968121377511070954) {
   out_968121377511070954[0] = 0;
   out_968121377511070954[1] = 0;
   out_968121377511070954[2] = 0;
   out_968121377511070954[3] = 1;
   out_968121377511070954[4] = 0;
   out_968121377511070954[5] = 0;
   out_968121377511070954[6] = 0;
   out_968121377511070954[7] = 0;
   out_968121377511070954[8] = 0;
}
void h_29(double *state, double *unused, double *out_9146673500510501765) {
   out_9146673500510501765[0] = state[1];
}
void H_29(double *state, double *unused, double *out_745241349358480079) {
   out_745241349358480079[0] = 0;
   out_745241349358480079[1] = 1;
   out_745241349358480079[2] = 0;
   out_745241349358480079[3] = 0;
   out_745241349358480079[4] = 0;
   out_745241349358480079[5] = 0;
   out_745241349358480079[6] = 0;
   out_745241349358480079[7] = 0;
   out_745241349358480079[8] = 0;
}
void h_28(double *state, double *unused, double *out_8818551678118530137) {
   out_8818551678118530137[0] = state[0];
}
void H_28(double *state, double *unused, double *out_1218388922206846172) {
   out_1218388922206846172[0] = 1;
   out_1218388922206846172[1] = 0;
   out_1218388922206846172[2] = 0;
   out_1218388922206846172[3] = 0;
   out_1218388922206846172[4] = 0;
   out_1218388922206846172[5] = 0;
   out_1218388922206846172[6] = 0;
   out_1218388922206846172[7] = 0;
   out_1218388922206846172[8] = 0;
}
void h_31(double *state, double *unused, double *out_385753714999675967) {
   out_385753714999675967[0] = state[8];
}
void H_31(double *state, double *unused, double *out_3302869598331696363) {
   out_3302869598331696363[0] = 0;
   out_3302869598331696363[1] = 0;
   out_3302869598331696363[2] = 0;
   out_3302869598331696363[3] = 0;
   out_3302869598331696363[4] = 0;
   out_3302869598331696363[5] = 0;
   out_3302869598331696363[6] = 0;
   out_3302869598331696363[7] = 0;
   out_3302869598331696363[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_6026569597240000968) {
  err_fun(nom_x, delta_x, out_6026569597240000968);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_5832300711159177108) {
  inv_err_fun(nom_x, true_x, out_5832300711159177108);
}
void car_H_mod_fun(double *state, double *out_2323102714426253726) {
  H_mod_fun(state, out_2323102714426253726);
}
void car_f_fun(double *state, double dt, double *out_2147009431094175261) {
  f_fun(state,  dt, out_2147009431094175261);
}
void car_F_fun(double *state, double dt, double *out_4545076970698607675) {
  F_fun(state,  dt, out_4545076970698607675);
}
void car_h_25(double *state, double *unused, double *out_4023203243253698317) {
  h_25(state, unused, out_4023203243253698317);
}
void car_H_25(double *state, double *unused, double *out_3272223636454735935) {
  H_25(state, unused, out_3272223636454735935);
}
void car_h_24(double *state, double *unused, double *out_2436480039536073458) {
  h_24(state, unused, out_2436480039536073458);
}
void car_H_24(double *state, double *unused, double *out_6830149235257059071) {
  H_24(state, unused, out_6830149235257059071);
}
void car_h_30(double *state, double *unused, double *out_6542268179701804114) {
  h_30(state, unused, out_6542268179701804114);
}
void car_H_30(double *state, double *unused, double *out_3142884689311495865) {
  H_30(state, unused, out_3142884689311495865);
}
void car_h_26(double *state, double *unused, double *out_5598758326800141679) {
  h_26(state, unused, out_5598758326800141679);
}
void car_H_26(double *state, double *unused, double *out_469279682419320289) {
  H_26(state, unused, out_469279682419320289);
}
void car_h_27(double *state, double *unused, double *out_9024876510914543962) {
  h_27(state, unused, out_9024876510914543962);
}
void car_H_27(double *state, double *unused, double *out_968121377511070954) {
  H_27(state, unused, out_968121377511070954);
}
void car_h_29(double *state, double *unused, double *out_9146673500510501765) {
  h_29(state, unused, out_9146673500510501765);
}
void car_H_29(double *state, double *unused, double *out_745241349358480079) {
  H_29(state, unused, out_745241349358480079);
}
void car_h_28(double *state, double *unused, double *out_8818551678118530137) {
  h_28(state, unused, out_8818551678118530137);
}
void car_H_28(double *state, double *unused, double *out_1218388922206846172) {
  H_28(state, unused, out_1218388922206846172);
}
void car_h_31(double *state, double *unused, double *out_385753714999675967) {
  h_31(state, unused, out_385753714999675967);
}
void car_H_31(double *state, double *unused, double *out_3302869598331696363) {
  H_31(state, unused, out_3302869598331696363);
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
