
----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3236.63 | 0.259306 | 72.2723ms | 2158 | 4890 | 13293.9 | 635.856 | 0.0880445 | 0.731691 | 1(Win) | true |
| Jsonifier (two-stage) | 2896.24 | 0.135103 | 82.6577ms | 2158 | 160 | 147.464 | 710.587 | 0.299905 | 0.822252 | 2(Loss) | true |
| Glaze | 2320.05 | 0.117177 | 98.935ms | 2158 | 320 | 345.733 | 887.062 | 0.151713 | 1.03411 | 3(Loss) | true |
| simdjson (ondemand) | 2016.52 | 0.0723924 | 112.993ms | 2158 | 320 | 174.676 | 1020.58 | 0.0523871 | 1.19308 | 4(Loss) | true |
