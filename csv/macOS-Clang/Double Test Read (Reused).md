
----
### Double Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Double%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Double%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1055.04 | 0.164551 | 180.493ms | 1811 | 80 | 580.481 | 1637 | 0.662955 | 1(Win) | true |
| Glaze | 936.438 | 0.305217 | 205.328ms | 1811 | 30 | 950.644 | 1844.33 | 0.00542231 | 2(Loss) | true |
| simdjson (ondemand) | 297.496 | 0.139001 | 601.896ms | 1811 | 30 | 1953.57 | 5805.47 | 0.358415 | 3(Loss) | true |
