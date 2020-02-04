/* Crowd Simulator Engine
** Copyright(C) 2018 - Inria Rennes - Rainbow - Julien Pettre
**
** This program is free software; you can redistribute it and/or
** modify it under the terms of the GNU General Public License
** as published by the Free Software Foundation; either version 3
** of the License, or (at your option) any later version.
**
** This program is distributed in the hope that it will be useful,
** but WITHOUT ANY WARRANTY; without even the implied warranty of
** MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.See the
** GNU General Public License for more details.
**
** You should have received a copy of the GNU General Public License
** along with this program.If not, see < https://www.gnu.org/licenses/>.
**
** Authors: Axel Lopez Gandia, Javad Amirian, Florian Berton,
**	Julien Legros, Lucas Pelerin, Beatriz Cabrero Daniel, Fabien Grzeskowiak,
**	Alicia Nicás Miquel, Alexandre Bonneau, Wouter Van toll, Benjamin Niay.
**
**	Contact : crowd_group@inria.fr
*/

#include "tools/localsearch.h"
#include "iostream"
using namespace std;

double LocalSearch::backtr(Vector2D &x0, Vector2D grad, double (*F)(Vector2D), double alpha_0, double gamma, double delta, double rhok)
{
    /*
        https://www.mathworks.com/matlabcentral/fileexchange/45572-backtracking-armijo-type?s_tid=FX_rc2_behav
        %% BACKTRACKING ARMIJO-TYPE
        % DESCRIPTION:
        % Search method along a coordinate axis in which the search should be conducted
        % in both directions of the axis. It should also take into account the fact that
        % one direction dk can be assigned such that alpha=0 represents a
        % local minimum point of the function g(alpha)=F(xk+alpha*dk), for which
        % may not be able to find positive or negative values ??of alpha
        % close to 0 for which g(alpha)<g(0). If you do not want to use any
        % derivative, numerical "finished" procedures must define can
        % discriminate the situation. The model presented is an outline
        % Backtracking Armijo-type, based on the condition of acceptability of type "Parabolic".
        %
        % function [alpha] = backtr(alpha_guess,Xk,dk,F,gamma,delta,rhok)
        % INPUT:
        %       NOTE: (*) indicates necessary input, the other variables are optional
        %       (*) alpha _guess - current steplength (1*1) [>0];
        %       (*) Xk           - current iterate    (N*1);
        %       (*) dk           - search direction   (N*1);
        %           gamma        - constant provided by the user (1*1) [>0];
        %           delta        - constant provided by the user (1*1) into the range [0,  1];
        %           rhok         - constant provided by the user (1*1) into the range [0,  1];
        %       (*) F            - function handle of the objective function (RN->R );
        % OUTPUT:
        %       alpha - value of alpha whether the condition holds (1*1);
        % REVISION:
        %       Ennio Condoleo - 21.15 13 Feb 2014
        % REFERENCE: https://goo.gl/TUoCYu
        %
    */

    const Vector2D& Xk = x0;
    const Vector2D& dk = grad;
    F(Xk); // test

	float dkSqrMag = dk.sqrMagnitude();
	float dkMag = sqrtf(dkSqrMag);

    // positive direction (+)alpha
    double alpha = alpha_0;
    while (F(Xk+(float)alpha*dk)>F(Xk)-gamma*alpha*alpha*dkSqrMag)
    {
        if (alpha*dkMag < rhok)
            alpha = 0;             //  % <-- failure to search for a value of alpha nonzero
        else
            alpha = alpha*delta;   //  % <-- reduction of the steplength
    }

    double alpha1 = alpha;
    double F1 = F(Xk+(float)alpha1*dk)-(F(Xk)-gamma*alpha1*alpha1*dkSqrMag);

    // negative direction (-)alpha
    alpha = alpha_0;
    while (F(Xk-(float)alpha*dk)>F(Xk)-gamma*alpha*alpha*dkSqrMag)
    {
        if (alpha*dkMag < rhok)
            alpha = 0;            //    % <-- failure to search for a value of alpha nonzero
        else
            alpha = alpha*delta;  //    % <-- reduction of the steplength
    }

    double alpha2 = -alpha;
    double F2 = F(Xk+(float)alpha2*dk)-(F(Xk)-gamma*alpha2*alpha2*dkSqrMag);
    // choice of the value of alpha for which it is provided with sufficient reduction
    if (F1<F2)
        alpha = alpha1;
    else
        alpha = alpha2;

    return alpha;
}
