
----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2930.07 | 0.68139 | 8149.07ms | 7351818 | 80 | 2.12674e+10 | 2.39286e+06 | 0.850629 | 0.844976 | 1(Win) | true |
| Jsonifier | 2851.87 | 0.0948832 | 8477.04ms | 7351818 | 160 | 8.7062e+08 | 2.45847e+06 | 0.715415 | 0.868143 | 2(Loss) | true |
| simdjson (ondemand) | 2465.26 | 0.11349 | 9709.22ms | 7351818 | 160 | 1.66686e+09 | 2.84402e+06 | 0.101269 | 1.0043 | 3(Loss) | true |
| Glaze | 2176.58 | 0.0684064 | 5219.07ms | 7351818 | 40 | 1.9422e+08 | 3.22122e+06 | 1.45761 | 1.13749 | 4(Loss) | true |
