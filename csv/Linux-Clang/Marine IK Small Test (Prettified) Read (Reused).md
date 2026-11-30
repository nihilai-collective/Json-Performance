
----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2938.11 | 0.17628 | 677.577ms | 18245 | 30 | 3269.47 | 5922.1 | 0.506882 | 0.838308 | 1(Win) | true |
| Jsonifier | 2785.41 | 0.0678504 | 712.991ms | 18245 | 80 | 1437.15 | 6246.75 | 0.278567 | 0.884862 | 2(Loss) | true |
| simdjson (ondemand) | 1922.04 | 0.130061 | 998.16ms | 18245 | 4890 | 677904 | 9052.79 | 0.2269 | 1.28376 | 3(Loss) | true |
| Glaze | 1872.21 | 0.134566 | 1013.08ms | 18245 | 2560 | 400397 | 9293.73 | 0.312732 | 1.31848 | 4(Loss) | true |
