
----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3497.93 | 0.12926 | 53.609ms | 1691 | 30 | 10.654 | 461.033 | 0.137184 | 0.667731 | 1(Win) | true |
| Jsonifier (two-stage) | 2645.27 | 0.188063 | 65.6177ms | 1691 | 4890 | 6427.85 | 609.641 | 0.066055 | 0.893389 | 2(Loss) | true |
| Glaze | 2224.06 | 0.156387 | 85.6888ms | 1691 | 30 | 38.5759 | 725.1 | 0.0780891 | 1.07215 | 3(Loss) | true |
| simdjson (ondemand) | 1715.37 | 0.115029 | 102.597ms | 1691 | 40 | 46.7788 | 940.125 | 0.167251 | 1.39914 | 4(Loss) | true |
