
----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 5621.81 | 0.383539 | 5875.01ms | 699405 | 40 | 8.28293e+06 | 118646 | 0.474256 | 0.440295 | 1(Win) | true |
| Glaze | 3928.83 | 0.244625 | 8917.3ms | 699405 | 40 | 6.89908e+06 | 169772 | 0.457835 | 0.630081 | 2(Loss) | true |
| simdjson (ondemand) | 2518.68 | 0.170277 | 7655.35ms | 767297 | 40 | 9.78938e+06 | 290530 | 0.0894375 | 0.982877 | 3(Loss) | true |
