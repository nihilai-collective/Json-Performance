
----
### Marine IK Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4428.15 | 0.103733 | 5158.37ms | 1834197 | 160 | 2.68658e+07 | 395025 | 0.257978 | 1.15703 | 6.03378 | 0.923177 | 0.00659684 | 0.0755369 | 3.00881e-06 | 1(Win) | true |
| simdjson (ondemand) | 4281.32 | 0.0481954 | 5288.94ms | 1834197 | 640 | 2.48158e+07 | 408572 | 0.0756336 | 1.18492 | 6.38433 | 0.869926 | 0.00434507 | 0.0754968 | 2.02916e-06 | 2(Loss) | true |
