
----
### Discord Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 11111.1 | 0.107517 | 806.96ms | 7376 | 160 | 74.1307 | 633.087 | 0.0217237 | 0.475693 | 1.59138 | 0.268438 | 0.000135575 | 1.18628e-05 | 0 | 1(Win) | true |
| Glaze | 2264.43 | 0.150062 | 1052.31ms | 7376 | 4890 | 106262 | 3106.44 | 0.474289 | 2.24878 | 4.56104 | 0.736719 | 0.000613941 | 3.85931e-05 | 9.75917e-06 | 2(Loss) | true |
