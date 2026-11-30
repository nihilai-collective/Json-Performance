
----
### Random Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 16642.1 | 0.196393 | 785.667ms | 9255 | 4890 | 5305.19 | 530.358 | 0.269905 | 0.327312 | 1.44225 | 0.247542 | 0.000267915 | 2.09913e-05 | 4.57388e-06 | 1(Win) | true |
| Glaze | 4528.4 | 0.177382 | 930.81ms | 9255 | 2560 | 30600 | 1949.09 | 0.170502 | 1.1402 | 4.61632 | 0.778498 | 0.000275062 | 2.03015e-05 | 2.06814e-06 | 2(Loss) | true |
