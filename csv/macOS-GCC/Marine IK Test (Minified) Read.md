
----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| simdjson (reflection) | 558.98 | 0.639798 | 9886.13ms | 1834197 | 160 | 6.41366e+10 | 3.12932e+06 | 1.59201 | 1(Win) | true |
| Jsonifier | 514.171 | 1.27958 | 9711.35ms | 1834197 | 30 | 5.68502e+10 | 3.40204e+06 | 2.23091 | 2(Loss) | true |
| Jsonifier (two-stage) | 492.728 | 0.619322 | 5409.27ms | 1834197 | 30 | 1.45022e+10 | 3.55009e+06 | 2.27777 | 3(Loss) | true |
| Glaze | 473.215 | 0.586135 | 5570.23ms | 1834197 | 80 | 3.75544e+10 | 3.69647e+06 | 2.82625 | 4(Loss) | true |
| simdjson (ondemand) | 439.127 | 1.19193 | 6103.64ms | 1834197 | 80 | 1.80346e+11 | 3.98342e+06 | 0.767401 | 5(Loss) | true |
