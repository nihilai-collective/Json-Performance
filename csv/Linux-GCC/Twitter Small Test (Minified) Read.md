
----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2789.88 | 0.197702 | 818.223ms | 2889 | 160 | 609.909 | 987.556 | 0.105802 | 1.93777 | 5.91866 | 0.998269 | 0.000694444 | 6.05746e-05 | 4.11042e-05 | 1(Win) | true |
| Glaze | 2380.46 | 0.0425521 | 832.84ms | 2889 | 640 | 155.238 | 1157.41 | 0.031445 | 2.23875 | 8.89131 | 1.55313 | 0.000347763 | 2.48789e-05 | 5.40845e-07 | 2(Loss) | true |
| Jsonifier (two-stage) | 2110.61 | 0.0691856 | 850.17ms | 2889 | 80 | 65.253 | 1305.39 | 0.123374 | 2.51672 | 8.36864 | 1.22776 | 0.000350467 | 8.65351e-05 | 1.7307e-05 | 3(Loss) | true |
| simdjson (reflection) | 1983.74 | 0.0774148 | 859.74ms | 2889 | 4890 | 5653.03 | 1388.87 | 0.0955872 | 2.65077 | 9.21461 | 1.30045 | 0.000353502 | 0.000141571 | 7.38999e-05 | 4(Loss) | true |
| simdjson (ondemand) | 1389.32 | 0.0404984 | 917.729ms | 2889 | 4890 | 3154.08 | 1983.1 | 0.0136243 | 3.78253 | 11.9979 | 2.40879 | 0.000348901 | 6.66798e-05 | 2.15895e-05 | 5(Loss) | true |
