
----
### Random Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Random%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Random%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1507.32 | 0.0270058 | 327.61ms | 5094 | 640 | 484.842 | 3222.95 | 0.07122 | 1(Win) | true |
| Jsonifier (two-stage) | 1204.95 | 0.0453505 | 410.28ms | 5094 | 160 | 534.892 | 4031.72 | 0.027586 | 2(Loss) | true |
| Glaze | 916.136 | 0.0646179 | 548.197ms | 5094 | 320 | 3757.12 | 5302.73 | 0.110787 | 3(Loss) | true |
| simdjson (ondemand) | 612.207 | 0.14231 | 801.146ms | 5094 | 4890 | 623589 | 7935.25 | 0.0982242 | 4(Loss) | true |
