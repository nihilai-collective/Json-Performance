
----
### Canada Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 4381.52 | 0.178376 | 1065.53ms | 14795 | 1280 | 42234.1 | 3220.26 | 0.0553203 | 1.1608 | 3.75735 | 0.37952 | 0.00049003 | 3.18942e-05 | 1.66336e-05 | 1(Win) | true |
| Glaze | 3828.64 | 0.135301 | 1108ms | 14795 | 2560 | 63647.7 | 3685.28 | 0.217243 | 1.33125 | 4.24475 | 0.486786 | 0.000965011 | 1.16435e-05 | 3.27391e-06 | 2(Loss) | true |
