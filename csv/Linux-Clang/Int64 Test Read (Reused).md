
----
### Int64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1685.58 | 0.160016 | 79.1914ms | 1313 | 40 | 56.5224 | 742.875 | 0.0661405 | 1.41573 | 1(Win) | true |
| Glaze | 895.889 | 0.300275 | 143.929ms | 1313 | 2560 | 45092 | 1397.69 | 0.774072 | 2.70806 | 2(Loss) | true |
| simdjson (ondemand) | 344.971 | 0.0420274 | 373.488ms | 1313 | 40 | 93.0872 | 3629.8 | 0.0303139 | 7.12129 | 3(Loss) | true |
