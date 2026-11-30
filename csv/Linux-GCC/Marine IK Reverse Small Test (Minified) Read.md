
----
### Marine IK Reverse Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 768.503 | 0.16747 | 1301.77ms | 4604 | 160 | 14647.8 | 5713.34 | 0.0063444 | 6.74323 | 24.9957 | 5.34492 | 0.00518435 | 9.50261e-05 | 4.88705e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 677.006 | 0.0914216 | 1381.14ms | 4604 | 640 | 22499 | 6485.49 | 0.0105995 | 7.64155 | 29.2016 | 5.83189 | 0.00629106 | 4.37799e-05 | 1.83265e-05 | 2(Loss) | true |
| simdjson (reflection) | 672.231 | 0.054028 | 1381.38ms | 4604 | 2560 | 31879.5 | 6531.56 | 0.0173885 | 7.63276 | 27.7733 | 5.3054 | 0.00611747 | 8.60325e-05 | 3.19016e-05 | 3(Loss) | true |
| Glaze | 642.778 | 0.0878125 | 1403.81ms | 4604 | 640 | 23027.3 | 6830.85 | 0.0161975 | 7.95712 | 33.2513 | 6.7904 | 0.00496341 | 6.41426e-05 | 1.66296e-05 | 4(Loss) | true |
| simdjson (ondemand) | 505.138 | 0.115064 | 1605.08ms | 4604 | 320 | 32009.5 | 8692.11 | 0.168395 | 10.2337 | 36.6399 | 7.37685 | 0.00616176 | 9.29898e-05 | 3.93679e-05 | 5(Loss) | true |
