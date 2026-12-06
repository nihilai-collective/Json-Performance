
----
### Marine IK Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2531.38 | 0.106879 | 8683.64ms | 7351818 | 40 | 3.5053e+08 | 2.76973e+06 | 0.611122 | 0.978058 | 1(Win) | true |
| Jsonifier | 2478.31 | 0.0737845 | 8779.94ms | 7351818 | 30 | 1.30716e+08 | 2.82904e+06 | 0.111793 | 0.999004 | 2(Loss) | true |
| simdjson (ondemand) | 2138.36 | 0.336533 | 10200.9ms | 7351818 | 160 | 1.94807e+10 | 3.2788e+06 | 0.110825 | 1.15783 | 3(Loss) | true |
| Glaze | 2038.68 | 0.135946 | 5156.49ms | 7351818 | 80 | 1.7487e+09 | 3.43911e+06 | 0.292129 | 1.21444 | 4(Loss) | true |
