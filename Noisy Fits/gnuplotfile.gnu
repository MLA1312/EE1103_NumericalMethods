set fit quiet
mean(x)=m
fit mean(x)'NoisyLagrangian.txt'using 1:2 via m
SST=FIT_WSSR/(FIT_NDF+1)
f(x)=A*exp(-x**2/2*sg**2)
fit f(x) 'NoisyLagrangian.txt' using 1:2 via A,sg
SSE=FIT_WSSR/(FIT_NDF+2)
set print 'Data.txt' append
print (SST-SSE)/SST,A,sg
set print
