
----
### Twitter Partial Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 9629.62 | 0.0673263 | 4645.44ms | 466906 | 2560 | 2.48113e+06 | 46240.3 | 0.163565 | 0.256888 | 1(Win) | true |
| Jsonifier | 9399.08 | 0.415514 | 4638.75ms | 466906 | 30 | 1.16247e+06 | 47374.5 | 0.391081 | 0.263228 | 2(Loss) | true |
| simdjson (ondemand) | 7565.42 | 0.267453 | 5893.95ms | 466906 | 80 | 1.98235e+06 | 58856.8 | 0.142791 | 0.327056 | 3(Loss) | true |
| Glaze | 3339.94 | 0.105667 | 6686.82ms | 466906 | 320 | 6.35048e+06 | 133319 | 0.00452883 | 0.741135 | 4(Loss) | true |
