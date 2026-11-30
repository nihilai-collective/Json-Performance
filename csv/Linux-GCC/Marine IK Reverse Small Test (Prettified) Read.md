
----
### Marine IK Reverse Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2456.24 | 0.0283779 | 1432.97ms | 18245 | 4890 | 19761.2 | 7083.9 | 0.173959 | 2.09387 | 8.6134 | 1.59807 | 0.00115111 | 1.36407e-05 | 5.36887e-06 | 1(Win) | true |
| simdjson (reflection) | 2391.53 | 0.0879119 | 1467.27ms | 18245 | 80 | 3272.8 | 7275.57 | 0.00824609 | 2.16636 | 8.63781 | 1.5169 | 0.000927651 | 1.78131e-05 | 4.79583e-06 | 2(Loss) | true |
| Jsonifier | 2121.62 | 0.0903408 | 1543.76ms | 18245 | 40 | 2195.74 | 8201.17 | 0.0236811 | 2.44013 | 8.8103 | 1.96731 | 0.00160044 | 3.4256e-05 | 2.60345e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1861.24 | 0.0383968 | 1666.61ms | 18245 | 2560 | 32984.7 | 9348.47 | 0.0438725 | 2.76023 | 10.4827 | 1.95922 | 0.00151788 | 2.55207e-05 | 1.26961e-05 | 4(Loss) | true |
| Glaze | 1812.9 | 0.0465178 | 1690.18ms | 18245 | 1280 | 25514.5 | 9597.75 | 0.19441 | 2.83409 | 12.295 | 2.43694 | 0.00312808 | 1.974e-05 | 6.63709e-06 | 5(Loss) | true |
