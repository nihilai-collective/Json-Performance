
----
### Int64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Int64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Int64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1568.02 | 0.124536 | 84.175ms | 1313 | 320 | 316.496 | 798.572 | 0.0497228 | 1(Win) | true |
| Glaze | 859.136 | 0.140002 | 149.742ms | 1313 | 160 | 666.188 | 1457.48 | 0.123224 | 2(Loss) | true |
| simdjson (ondemand) | 325.374 | 0.0843593 | 389.945ms | 1313 | 4890 | 51539.5 | 3848.42 | 0.0741047 | 3(Loss) | true |
