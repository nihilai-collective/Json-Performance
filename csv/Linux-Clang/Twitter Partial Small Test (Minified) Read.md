
----
### Twitter Partial Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 7239.48 | 0.234171 | 40.7951ms | 2889 | 80 | 63.5386 | 380.575 | 0.39911 | 0.318004 | 1(Win) | true |
| Jsonifier | 7187.54 | 0.257575 | 39.8266ms | 2889 | 40 | 38.9942 | 383.325 | 0.01522 | 0.319903 | 2(Loss) | true |
| simdjson (ondemand) | 6313.3 | 0.0901615 | 46.9865ms | 2889 | 160 | 24.771 | 436.406 | 0.0845684 | 0.366619 | 3(Loss) | true |
| Glaze | 3193.84 | 0.0680561 | 89.191ms | 2889 | 160 | 55.1472 | 862.65 | 0.0434518 | 0.751103 | 4(Loss) | true |
