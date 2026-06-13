function [Z, Dz, MaxPm] = ZeroSearch(OpenLoopBase, wxo)

s = tf('s');

WnRes = 0.01;
ZetaRes = 10^-3;

%2D search for Z 

wnz_range = wxo:WnRes:(wxo*2);  % Search from low freq to above wxo
zeta_range = ZetaRes:ZetaRes:1;    % Search from underdamped to overdamped

MaxPm = -inf;

prevPm = -inf;

for wnz = wnz_range
    wnz2 = wnz*wnz;

    for zeta = zeta_range
        Dz = (s^2 + 2*zeta*wnz*s + wnz2) / wnz2;
        [~, Pm] = margin(OpenLoopBase*Dz);

        if Pm < prevPm
            break;      % decreasing --> break early
        end

        prevPm = Pm;

        if Pm > MaxPm
            MaxPm = Pm
            zeta_optimal = zeta
            wnz_optimal  = wnz
        end
    end
end


Dz = (s^2 + 2*zeta_optimal*wnz_optimal*s + wnz_optimal^2)/(wnz_optimal^2)

Z = zero((s^2 + 2*zeta_optimal*wnz_optimal*s + wnz_optimal^2)).';


end