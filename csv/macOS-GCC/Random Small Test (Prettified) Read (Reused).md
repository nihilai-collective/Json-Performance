
----
### Random Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2220.37 | 0.438815 | 439.922ms | 8051 | 1280 | 294729 | 3458 | 0.848721 | 1(Win) | true |
| Jsonifier (two-stage) | 2005.49 | 0.219572 | 494.518ms | 8051 | 2560 | 180905 | 3828.5 | 0.101971 | 2(Loss) | true |
| simdjson (reflection) | 1596.2 | 0.197009 | 575.462ms | 8051 | 2560 | 229899 | 4810.2 | 0.0332737 | 3(Loss) | true |
| Glaze | 1576.14 | 0.315478 | 591.557ms | 8051 | 1280 | 302313 | 4871.4 | 1.04123 | 4(Loss) | true |
| simdjson (ondemand) | 1409.74 | 0.304336 | 646.999ms | 8051 | 1280 | 351671 | 5446.4 | 0.0953848 | 5(Loss) | true |
