s = serialport("COM6", 115200);
data = zeros(1000, 2);

boot_read = readline(s);
timeout = 100;  % max attempts
attempts = 0;
while strtrim(boot_read) ~= "BOOTED"
    boot_read = readline(s);
end

bad_rows = 0;
for i = 1:1000
    line = readline(s);
    vals = str2double(split(char(line), ","));
    data(i,:) = vals';
end


time    = data(:,2) / 50000;
position = data(:,1);


figure(1); plot(time, position); xlabel('Time'); ylabel('Position');
