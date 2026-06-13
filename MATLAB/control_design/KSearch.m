function K = KSearch(Ko,Loop,TargPM)


TargOffset = 0.001;



% Coarse Search 
K_low = Ko;
K_high = Ko;

% Expand K until crossing target PM
coarse_step = 0.5*Ko;  % Course step needs to change based on relative value of Ko.
[~, Pmo] = margin(K_high * Loop);
if(Pmo > TargPM)
    while true
        K_high = K_high + coarse_step;
        [~, Pm] = margin(K_high * Loop);
    
        if Pm < TargPM    % crossed target from above
            break;
        end
    end

else

    while true
        K_low = K_low - coarse_step;
        [~, Pm] = margin(K_low * Loop);
    
        if Pm > TargPM    % crossed target from below
            break;
        end
    end

end

% At this point:
%   K_low  --> too low PM
%   K_high --> overshot (Pm < TargPM)


% Binary Search
while true

    K_mid = (K_low + K_high)/2;
    [~, Pm_mid] = margin(K_mid * Loop);

    if abs(Pm_mid - TargPM) < TargOffset
        K_opt = K_mid
        break;
    end

    % Narrow interval
    if Pm_mid > TargPM
        K_low = K_mid; 
    else
        K_high = K_mid;
    end

end

K = K_opt;
end