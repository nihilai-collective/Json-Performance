
----
### Double Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Double%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Double%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1105.86 | 0.11681 | 157.572ms | 1811 | 4890 | 16274.6 | 1561.78 | 0.0611258 | 2.69682 | 1(Win) | true |
| Glaze | 574.699 | 0.0958187 | 302.322ms | 1811 | 1280 | 10613.7 | 3005.23 | 0.0337838 | 5.21749 | 2(Loss) | true |
| simdjson (ondemand) | 361.532 | 0.170389 | 484.191ms | 1811 | 320 | 21202.1 | 4777.19 | 0.0588389 | 8.37529 | 3(Loss) | true |
