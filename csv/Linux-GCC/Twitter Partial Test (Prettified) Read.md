
----
### Twitter Partial Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 9495.11 | 0.0382122 | 7100.79ms | 631514 | 2560 | 1.50387e+06 | 63428.3 | 0.133513 | 0.53045 | 2.68566 | 0.310142 | 0.000775209 | 3.65194e-06 | 2.29793e-06 | 1(Win) | true |
| Jsonifier | 9460.18 | 0.0402807 | 7105.28ms | 631514 | 2560 | 1.68346e+06 | 63662.5 | 0.074478 | 0.533049 | 2.68566 | 0.310142 | 0.000773741 | 1.65822e-05 | 1.44556e-05 | 2(Loss) | true |
| simdjson (ondemand) | 8340.07 | 0.0205267 | 7980.94ms | 631514 | 2560 | 562480 | 72212.7 | 0.05246 | 0.604971 | 3.02907 | 0.289994 | 0.000666756 | 2.48411e-05 | 4.65214e-06 | 3(Loss) | true |
| simdjson (reflection) | 8178.45 | 0.0233583 | 8104.24ms | 631514 | 4890 | 1.44682e+06 | 73639.8 | 0.0443929 | 0.616326 | 3.00697 | 0.28912 | 0.000731461 | 3.56753e-05 | 9.17618e-06 | 4(Loss) | true |
| Glaze | 3817.01 | 0.0485075 | 8436.22ms | 631514 | 1280 | 7.49805e+06 | 157783 | 0.00762461 | 1.3162 | 5.8565 | 0.962425 | 0.00136279 | 1.47129e-05 | 1.15929e-05 | 5(Loss) | true |
