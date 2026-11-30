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
void err_fun(double *nom_x, double *delta_x, double *out_3911786354042064155) {
   out_3911786354042064155[0] = delta_x[0] + nom_x[0];
   out_3911786354042064155[1] = delta_x[1] + nom_x[1];
   out_3911786354042064155[2] = delta_x[2] + nom_x[2];
   out_3911786354042064155[3] = delta_x[3] + nom_x[3];
   out_3911786354042064155[4] = delta_x[4] + nom_x[4];
   out_3911786354042064155[5] = delta_x[5] + nom_x[5];
   out_3911786354042064155[6] = delta_x[6] + nom_x[6];
   out_3911786354042064155[7] = delta_x[7] + nom_x[7];
   out_3911786354042064155[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_5083852074412776924) {
   out_5083852074412776924[0] = -nom_x[0] + true_x[0];
   out_5083852074412776924[1] = -nom_x[1] + true_x[1];
   out_5083852074412776924[2] = -nom_x[2] + true_x[2];
   out_5083852074412776924[3] = -nom_x[3] + true_x[3];
   out_5083852074412776924[4] = -nom_x[4] + true_x[4];
   out_5083852074412776924[5] = -nom_x[5] + true_x[5];
   out_5083852074412776924[6] = -nom_x[6] + true_x[6];
   out_5083852074412776924[7] = -nom_x[7] + true_x[7];
   out_5083852074412776924[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_8631509380512325248) {
   out_8631509380512325248[0] = 1.0;
   out_8631509380512325248[1] = 0.0;
   out_8631509380512325248[2] = 0.0;
   out_8631509380512325248[3] = 0.0;
   out_8631509380512325248[4] = 0.0;
   out_8631509380512325248[5] = 0.0;
   out_8631509380512325248[6] = 0.0;
   out_8631509380512325248[7] = 0.0;
   out_8631509380512325248[8] = 0.0;
   out_8631509380512325248[9] = 0.0;
   out_8631509380512325248[10] = 1.0;
   out_8631509380512325248[11] = 0.0;
   out_8631509380512325248[12] = 0.0;
   out_8631509380512325248[13] = 0.0;
   out_8631509380512325248[14] = 0.0;
   out_8631509380512325248[15] = 0.0;
   out_8631509380512325248[16] = 0.0;
   out_8631509380512325248[17] = 0.0;
   out_8631509380512325248[18] = 0.0;
   out_8631509380512325248[19] = 0.0;
   out_8631509380512325248[20] = 1.0;
   out_8631509380512325248[21] = 0.0;
   out_8631509380512325248[22] = 0.0;
   out_8631509380512325248[23] = 0.0;
   out_8631509380512325248[24] = 0.0;
   out_8631509380512325248[25] = 0.0;
   out_8631509380512325248[26] = 0.0;
   out_8631509380512325248[27] = 0.0;
   out_8631509380512325248[28] = 0.0;
   out_8631509380512325248[29] = 0.0;
   out_8631509380512325248[30] = 1.0;
   out_8631509380512325248[31] = 0.0;
   out_8631509380512325248[32] = 0.0;
   out_8631509380512325248[33] = 0.0;
   out_8631509380512325248[34] = 0.0;
   out_8631509380512325248[35] = 0.0;
   out_8631509380512325248[36] = 0.0;
   out_8631509380512325248[37] = 0.0;
   out_8631509380512325248[38] = 0.0;
   out_8631509380512325248[39] = 0.0;
   out_8631509380512325248[40] = 1.0;
   out_8631509380512325248[41] = 0.0;
   out_8631509380512325248[42] = 0.0;
   out_8631509380512325248[43] = 0.0;
   out_8631509380512325248[44] = 0.0;
   out_8631509380512325248[45] = 0.0;
   out_8631509380512325248[46] = 0.0;
   out_8631509380512325248[47] = 0.0;
   out_8631509380512325248[48] = 0.0;
   out_8631509380512325248[49] = 0.0;
   out_8631509380512325248[50] = 1.0;
   out_8631509380512325248[51] = 0.0;
   out_8631509380512325248[52] = 0.0;
   out_8631509380512325248[53] = 0.0;
   out_8631509380512325248[54] = 0.0;
   out_8631509380512325248[55] = 0.0;
   out_8631509380512325248[56] = 0.0;
   out_8631509380512325248[57] = 0.0;
   out_8631509380512325248[58] = 0.0;
   out_8631509380512325248[59] = 0.0;
   out_8631509380512325248[60] = 1.0;
   out_8631509380512325248[61] = 0.0;
   out_8631509380512325248[62] = 0.0;
   out_8631509380512325248[63] = 0.0;
   out_8631509380512325248[64] = 0.0;
   out_8631509380512325248[65] = 0.0;
   out_8631509380512325248[66] = 0.0;
   out_8631509380512325248[67] = 0.0;
   out_8631509380512325248[68] = 0.0;
   out_8631509380512325248[69] = 0.0;
   out_8631509380512325248[70] = 1.0;
   out_8631509380512325248[71] = 0.0;
   out_8631509380512325248[72] = 0.0;
   out_8631509380512325248[73] = 0.0;
   out_8631509380512325248[74] = 0.0;
   out_8631509380512325248[75] = 0.0;
   out_8631509380512325248[76] = 0.0;
   out_8631509380512325248[77] = 0.0;
   out_8631509380512325248[78] = 0.0;
   out_8631509380512325248[79] = 0.0;
   out_8631509380512325248[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_8422851872644073845) {
   out_8422851872644073845[0] = state[0];
   out_8422851872644073845[1] = state[1];
   out_8422851872644073845[2] = state[2];
   out_8422851872644073845[3] = state[3];
   out_8422851872644073845[4] = state[4];
   out_8422851872644073845[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_8422851872644073845[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_8422851872644073845[7] = state[7];
   out_8422851872644073845[8] = state[8];
}
void F_fun(double *state, double dt, double *out_3191485522034494131) {
   out_3191485522034494131[0] = 1;
   out_3191485522034494131[1] = 0;
   out_3191485522034494131[2] = 0;
   out_3191485522034494131[3] = 0;
   out_3191485522034494131[4] = 0;
   out_3191485522034494131[5] = 0;
   out_3191485522034494131[6] = 0;
   out_3191485522034494131[7] = 0;
   out_3191485522034494131[8] = 0;
   out_3191485522034494131[9] = 0;
   out_3191485522034494131[10] = 1;
   out_3191485522034494131[11] = 0;
   out_3191485522034494131[12] = 0;
   out_3191485522034494131[13] = 0;
   out_3191485522034494131[14] = 0;
   out_3191485522034494131[15] = 0;
   out_3191485522034494131[16] = 0;
   out_3191485522034494131[17] = 0;
   out_3191485522034494131[18] = 0;
   out_3191485522034494131[19] = 0;
   out_3191485522034494131[20] = 1;
   out_3191485522034494131[21] = 0;
   out_3191485522034494131[22] = 0;
   out_3191485522034494131[23] = 0;
   out_3191485522034494131[24] = 0;
   out_3191485522034494131[25] = 0;
   out_3191485522034494131[26] = 0;
   out_3191485522034494131[27] = 0;
   out_3191485522034494131[28] = 0;
   out_3191485522034494131[29] = 0;
   out_3191485522034494131[30] = 1;
   out_3191485522034494131[31] = 0;
   out_3191485522034494131[32] = 0;
   out_3191485522034494131[33] = 0;
   out_3191485522034494131[34] = 0;
   out_3191485522034494131[35] = 0;
   out_3191485522034494131[36] = 0;
   out_3191485522034494131[37] = 0;
   out_3191485522034494131[38] = 0;
   out_3191485522034494131[39] = 0;
   out_3191485522034494131[40] = 1;
   out_3191485522034494131[41] = 0;
   out_3191485522034494131[42] = 0;
   out_3191485522034494131[43] = 0;
   out_3191485522034494131[44] = 0;
   out_3191485522034494131[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_3191485522034494131[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_3191485522034494131[47] = -dt*stiffness_front*state[0]/state[1];
   out_3191485522034494131[48] = -dt*stiffness_front*state[0]/state[1];
   out_3191485522034494131[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_3191485522034494131[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_3191485522034494131[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_3191485522034494131[52] = dt*stiffness_front*state[0]/state[1];
   out_3191485522034494131[53] = -9.8100000000000005*dt;
   out_3191485522034494131[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_3191485522034494131[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_3191485522034494131[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_3191485522034494131[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_3191485522034494131[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_3191485522034494131[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_3191485522034494131[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_3191485522034494131[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_3191485522034494131[62] = 0;
   out_3191485522034494131[63] = 0;
   out_3191485522034494131[64] = 0;
   out_3191485522034494131[65] = 0;
   out_3191485522034494131[66] = 0;
   out_3191485522034494131[67] = 0;
   out_3191485522034494131[68] = 0;
   out_3191485522034494131[69] = 0;
   out_3191485522034494131[70] = 1;
   out_3191485522034494131[71] = 0;
   out_3191485522034494131[72] = 0;
   out_3191485522034494131[73] = 0;
   out_3191485522034494131[74] = 0;
   out_3191485522034494131[75] = 0;
   out_3191485522034494131[76] = 0;
   out_3191485522034494131[77] = 0;
   out_3191485522034494131[78] = 0;
   out_3191485522034494131[79] = 0;
   out_3191485522034494131[80] = 1;
}
void h_25(double *state, double *unused, double *out_3829175281740838015) {
   out_3829175281740838015[0] = state[6];
}
void H_25(double *state, double *unused, double *out_4911542868012561528) {
   out_4911542868012561528[0] = 0;
   out_4911542868012561528[1] = 0;
   out_4911542868012561528[2] = 0;
   out_4911542868012561528[3] = 0;
   out_4911542868012561528[4] = 0;
   out_4911542868012561528[5] = 0;
   out_4911542868012561528[6] = 1;
   out_4911542868012561528[7] = 0;
   out_4911542868012561528[8] = 0;
}
void h_24(double *state, double *unused, double *out_907842905137521494) {
   out_907842905137521494[0] = state[4];
   out_907842905137521494[1] = state[5];
}
void H_24(double *state, double *unused, double *out_5382000350055900252) {
   out_5382000350055900252[0] = 0;
   out_5382000350055900252[1] = 0;
   out_5382000350055900252[2] = 0;
   out_5382000350055900252[3] = 0;
   out_5382000350055900252[4] = 1;
   out_5382000350055900252[5] = 0;
   out_5382000350055900252[6] = 0;
   out_5382000350055900252[7] = 0;
   out_5382000350055900252[8] = 0;
   out_5382000350055900252[9] = 0;
   out_5382000350055900252[10] = 0;
   out_5382000350055900252[11] = 0;
   out_5382000350055900252[12] = 0;
   out_5382000350055900252[13] = 0;
   out_5382000350055900252[14] = 1;
   out_5382000350055900252[15] = 0;
   out_5382000350055900252[16] = 0;
   out_5382000350055900252[17] = 0;
}
void h_30(double *state, double *unused, double *out_3553981219456332126) {
   out_3553981219456332126[0] = state[4];
}
void H_30(double *state, double *unused, double *out_9007504875569381890) {
   out_9007504875569381890[0] = 0;
   out_9007504875569381890[1] = 0;
   out_9007504875569381890[2] = 0;
   out_9007504875569381890[3] = 0;
   out_9007504875569381890[4] = 1;
   out_9007504875569381890[5] = 0;
   out_9007504875569381890[6] = 0;
   out_9007504875569381890[7] = 0;
   out_9007504875569381890[8] = 0;
}
void h_26(double *state, double *unused, double *out_8100519880621487711) {
   out_8100519880621487711[0] = state[7];
}
void H_26(double *state, double *unused, double *out_8653046186886617752) {
   out_8653046186886617752[0] = 0;
   out_8653046186886617752[1] = 0;
   out_8653046186886617752[2] = 0;
   out_8653046186886617752[3] = 0;
   out_8653046186886617752[4] = 0;
   out_8653046186886617752[5] = 0;
   out_8653046186886617752[6] = 0;
   out_8653046186886617752[7] = 1;
   out_8653046186886617752[8] = 0;
}
void h_27(double *state, double *unused, double *out_8218527274554864455) {
   out_8218527274554864455[0] = state[3];
}
void H_27(double *state, double *unused, double *out_7215645126956226509) {
   out_7215645126956226509[0] = 0;
   out_7215645126956226509[1] = 0;
   out_7215645126956226509[2] = 0;
   out_7215645126956226509[3] = 1;
   out_7215645126956226509[4] = 0;
   out_7215645126956226509[5] = 0;
   out_7215645126956226509[6] = 0;
   out_7215645126956226509[7] = 0;
   out_7215645126956226509[8] = 0;
}
void h_29(double *state, double *unused, double *out_1447692048204513519) {
   out_1447692048204513519[0] = state[1];
}
void H_29(double *state, double *unused, double *out_8929007853825777542) {
   out_8929007853825777542[0] = 0;
   out_8929007853825777542[1] = 1;
   out_8929007853825777542[2] = 0;
   out_8929007853825777542[3] = 0;
   out_8929007853825777542[4] = 0;
   out_8929007853825777542[5] = 0;
   out_8929007853825777542[6] = 0;
   out_8929007853825777542[7] = 0;
   out_8929007853825777542[8] = 0;
}
void h_28(double *state, double *unused, double *out_187129545089362198) {
   out_187129545089362198[0] = state[0];
}
void H_28(double *state, double *unused, double *out_6965377582260451291) {
   out_6965377582260451291[0] = 1;
   out_6965377582260451291[1] = 0;
   out_6965377582260451291[2] = 0;
   out_6965377582260451291[3] = 0;
   out_6965377582260451291[4] = 0;
   out_6965377582260451291[5] = 0;
   out_6965377582260451291[6] = 0;
   out_6965377582260451291[7] = 0;
   out_6965377582260451291[8] = 0;
}
void h_31(double *state, double *unused, double *out_7466624809994860365) {
   out_7466624809994860365[0] = state[8];
}
void H_31(double *state, double *unused, double *out_4880896906135601100) {
   out_4880896906135601100[0] = 0;
   out_4880896906135601100[1] = 0;
   out_4880896906135601100[2] = 0;
   out_4880896906135601100[3] = 0;
   out_4880896906135601100[4] = 0;
   out_4880896906135601100[5] = 0;
   out_4880896906135601100[6] = 0;
   out_4880896906135601100[7] = 0;
   out_4880896906135601100[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_3911786354042064155) {
  err_fun(nom_x, delta_x, out_3911786354042064155);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_5083852074412776924) {
  inv_err_fun(nom_x, true_x, out_5083852074412776924);
}
void car_H_mod_fun(double *state, double *out_8631509380512325248) {
  H_mod_fun(state, out_8631509380512325248);
}
void car_f_fun(double *state, double dt, double *out_8422851872644073845) {
  f_fun(state,  dt, out_8422851872644073845);
}
void car_F_fun(double *state, double dt, double *out_3191485522034494131) {
  F_fun(state,  dt, out_3191485522034494131);
}
void car_h_25(double *state, double *unused, double *out_3829175281740838015) {
  h_25(state, unused, out_3829175281740838015);
}
void car_H_25(double *state, double *unused, double *out_4911542868012561528) {
  H_25(state, unused, out_4911542868012561528);
}
void car_h_24(double *state, double *unused, double *out_907842905137521494) {
  h_24(state, unused, out_907842905137521494);
}
void car_H_24(double *state, double *unused, double *out_5382000350055900252) {
  H_24(state, unused, out_5382000350055900252);
}
void car_h_30(double *state, double *unused, double *out_3553981219456332126) {
  h_30(state, unused, out_3553981219456332126);
}
void car_H_30(double *state, double *unused, double *out_9007504875569381890) {
  H_30(state, unused, out_9007504875569381890);
}
void car_h_26(double *state, double *unused, double *out_8100519880621487711) {
  h_26(state, unused, out_8100519880621487711);
}
void car_H_26(double *state, double *unused, double *out_8653046186886617752) {
  H_26(state, unused, out_8653046186886617752);
}
void car_h_27(double *state, double *unused, double *out_8218527274554864455) {
  h_27(state, unused, out_8218527274554864455);
}
void car_H_27(double *state, double *unused, double *out_7215645126956226509) {
  H_27(state, unused, out_7215645126956226509);
}
void car_h_29(double *state, double *unused, double *out_1447692048204513519) {
  h_29(state, unused, out_1447692048204513519);
}
void car_H_29(double *state, double *unused, double *out_8929007853825777542) {
  H_29(state, unused, out_8929007853825777542);
}
void car_h_28(double *state, double *unused, double *out_187129545089362198) {
  h_28(state, unused, out_187129545089362198);
}
void car_H_28(double *state, double *unused, double *out_6965377582260451291) {
  H_28(state, unused, out_6965377582260451291);
}
void car_h_31(double *state, double *unused, double *out_7466624809994860365) {
  h_31(state, unused, out_7466624809994860365);
}
void car_H_31(double *state, double *unused, double *out_4880896906135601100) {
  H_31(state, unused, out_4880896906135601100);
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
