
----
### Discord Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 13307.4 | 0.104232 | 1150.01ms | 56369 | 1280 | 22693.8 | 4039.68 | 0.200351 | 0.378644 | 1.46664 | 0.207721 | 0.000203583 | 1.10184e-05 | 3.93612e-06 | 1(Win) | true |
| Glaze | 5361.14 | 0.0924367 | 1746.6ms | 56369 | 2560 | 219936 | 10027.3 | 0.0864975 | 0.943938 | 3.41113 | 0.467048 | 0.00011396 | 1.99578e-05 | 9.58389e-06 | 2(Loss) | true |
