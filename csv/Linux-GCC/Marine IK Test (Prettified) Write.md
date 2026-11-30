
----
### Marine IK Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 8451.58 | 0.069097 | 7204.05ms | 10018896 | 30 | 1.83064e+07 | 1.13053e+06 | 0.0103481 | 0.597276 | 2.2454 | 0.299759 | 0.001074 | 0.025145 | 0.000125323 | 1(Win) | true |
| Glaze | 3082.22 | 0.304623 | 9634.21ms | 9930228 | 80 | 7.00817e+09 | 3.07252e+06 | 0.215863 | 1.61749 | 4.41438 | 0.474337 | 0.000746543 | 0.0755866 | 0.00984875 | 2(Loss) | true |
| simdjson (reflection) | 434.985 | 0.561433 | 6620.52ms | 10018896 | 30 | 4.56255e+11 | 2.19657e+07 | 0.541989 | 11.5129 | 35.8507 | 5.249 | 0.0159027 | 0.314136 | 0.157586 | 3(Loss) | true |
