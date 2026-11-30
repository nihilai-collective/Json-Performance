
----
### Marine IK Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2018.23 | 0.206886 | 5352.12ms | 7351818 | 30 | 1.54965e+09 | 3.47396e+06 | 1.41317 | 1.22671 | 1(Win) | true |
| Jsonifier | 1882.88 | 0.72897 | 5674.05ms | 7351818 | 40 | 2.9473e+10 | 3.72368e+06 | 0.913998 | 1.31487 | 2(Loss) | true |
| Glaze | 639.575 | 1.62141 | 7720.97ms | 7351818 | 30 | 9.47791e+11 | 1.09623e+07 | 1.76236 | 3.87094 | 3(Loss) | true |
| simdjson (ondemand) | 452.816 | 1.62391 | 10876.5ms | 7351818 | 40 | 2.52888e+12 | 1.54836e+07 | 1.14317 | 5.46744 | 4(Loss) | true |
