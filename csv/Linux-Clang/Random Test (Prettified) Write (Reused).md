
----
### Random Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 14114.7 | 0.0714299 | 6463.68ms | 837491 | 2560 | 4.18231e+06 | 56585.9 | 0.0748198 | 0.358412 | 1.39509 | 0.240864 | 0.000457021 | 0.014363 | 2.59051e-05 | 1(Win) | true |
| Glaze | 4444.52 | 0.118054 | 9635.79ms | 837491 | 640 | 2.88039e+07 | 179703 | 0.139955 | 1.13197 | 4.56028 | 0.768648 | 0.00630956 | 0.0159499 | 2.62092e-05 | 2(Loss) | true |
