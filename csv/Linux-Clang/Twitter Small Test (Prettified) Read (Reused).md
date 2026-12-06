
----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3495.57 | 0.0864188 | 112.707ms | 3808 | 80 | 64.4859 | 1038.91 | 0.131319 | 0.69075 | 1(Win) | true |
| Jsonifier (two-stage) | 2484.92 | 0.242266 | 153.347ms | 3808 | 40 | 501.433 | 1461.45 | 0.521598 | 0.979543 | 2(Loss) | true |
| Glaze | 2410.87 | 0.0393452 | 155.103ms | 3808 | 160 | 56.2018 | 1506.34 | 0.265253 | 1.00865 | 3(Loss) | true |
| simdjson (ondemand) | 1385.5 | 0.0428927 | 288.026ms | 3808 | 160 | 202.242 | 2621.15 | 0.306144 | 1.76815 | 4(Loss) | true |
