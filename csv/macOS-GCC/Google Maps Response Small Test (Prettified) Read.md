
----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2183.59 | 0.428236 | 437.839ms | 9378 | 2560 | 787559 | 4095.8 | 0.185901 | 1(Win) | true |
| Jsonifier (two-stage) | 2077.87 | 0.575588 | 446.758ms | 9378 | 1280 | 785631 | 4304.2 | 0.274904 | 2(Loss) | true |
| simdjson (reflection) | 1819.53 | 0.313243 | 503.956ms | 9378 | 4890 | 1.15924e+06 | 4915.3 | 1.40997 | 3(Loss) | true |
| Glaze | 1565.31 | 0.290668 | 612.036ms | 9378 | 1280 | 353041 | 5713.6 | 0.513687 | 4(Loss) | true |
| simdjson (ondemand) | 1348.23 | 0.251228 | 665.642ms | 9378 | 4890 | 1.35811e+06 | 6633.54 | 0.608807 | 5(Loss) | true |
