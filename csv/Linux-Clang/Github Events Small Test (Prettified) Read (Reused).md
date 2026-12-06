
----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3415.9 | 0.0351715 | 70.8345ms | 2158 | 1280 | 57.476 | 602.486 | 0.808777 | 0.692572 | 1(Win) | true |
| Jsonifier (two-stage) | 2938.63 | 0.112842 | 80.6905ms | 2158 | 1280 | 799.394 | 700.335 | 0.609914 | 0.809229 | 2(Loss) | true |
| Glaze | 2398.95 | 0.0858893 | 95.2202ms | 2158 | 160 | 86.8678 | 857.888 | 0.132769 | 1.00002 | 3(Loss) | true |
| simdjson (ondemand) | 2041.8 | 0.0831123 | 110.981ms | 2158 | 160 | 112.287 | 1007.95 | 0.156014 | 1.17694 | 4(Loss) | true |
