
----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 18269 | 0.0555218 | 996.698ms | 53331 | 80 | 191.139 | 2783.97 | 0.151992 | 0.286264 | 1.45394 | 0.08496 | 0.000105473 | 2.57824e-06 | 0 | 1(Win) | true |
| simdjson (stage-1) | 15473 | 0.01959 | 1045.8ms | 53331 | 160 | 66.344 | 3287.04 | 0.0112195 | 0.337135 | 1.74743 | 0.0651966 | 3.79704e-05 | 5.85963e-06 | 9.37541e-07 | 2(Loss) | true |
