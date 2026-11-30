
----
### Random Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2832.45 | 0.0438694 | 318.392ms | 8051 | 80 | 113.133 | 2710.74 | 0.106634 | 0.865313 | 1(Win) | true |
| Jsonifier (two-stage) | 2666.65 | 0.352242 | 330.835ms | 8051 | 640 | 65830.7 | 2879.28 | 0.507135 | 0.918895 | 2(Loss) | true |
| simdjson (reflection) | 2272.58 | 0.223368 | 412.062ms | 8051 | 2560 | 145795 | 3378.55 | 0.570818 | 1.08065 | 3(Loss) | true |
| simdjson (ondemand) | 2222.64 | 0.0711636 | 402.535ms | 8051 | 80 | 483.467 | 3454.46 | 0.326406 | 1.10522 | 4(Loss) | true |
| Glaze | 1852.66 | 0.0540958 | 470.233ms | 8051 | 40 | 201.046 | 4144.32 | 0.106257 | 1.32744 | 5(Loss) | true |
