function [Kp, Ki, Kd] = PIDGains(K,wp,Z)
Kp = K*(1/-wp - (Z(1) + Z(2))/(Z(1) * Z(2)));
Ki = K;
Kd = K*(-(Z(1) + Z(2) + wp)/(Z(1) * Z(2) * -wp) + 1/wp^2);
end