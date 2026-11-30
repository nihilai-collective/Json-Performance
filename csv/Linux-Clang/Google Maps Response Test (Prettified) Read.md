
----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3302.84 | 0.111638 | 741.592ms | 25388 | 40 | 2678.96 | 7330.62 | 0.0262666 | 0.746724 | 1(Win) | true |
| Jsonifier (two-stage) | 3171.07 | 0.371237 | 779.356ms | 25388 | 30 | 24102.8 | 7635.23 | 0.162142 | 0.77774 | 2(Loss) | true |
| Glaze | 2225.47 | 0.0932966 | 1089.95ms | 25388 | 4890 | 503796 | 10879.5 | 0.104793 | 1.10947 | 3(Loss) | true |
| simdjson (ondemand) | 1869.78 | 0.196361 | 1322.7ms | 25388 | 40 | 25861.1 | 12949 | 0.56326 | 1.32122 | 4(Loss) | true |
