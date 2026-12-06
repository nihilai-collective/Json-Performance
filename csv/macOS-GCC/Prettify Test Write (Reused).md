
----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2965.62 | 0.246442 | 5729.36ms | 699405 | 1280 | 3.93247e+08 | 224912 | 1.83723 | 1(Win) | true |
| Glaze | 2079.78 | 0.445712 | 8094.49ms | 699405 | 320 | 6.53852e+08 | 320709 | 1.50452 | 2(Loss) | true |
| simdjson (ondemand) | 1398.86 | 0.970039 | 6477.35ms | 767297 | 40 | 1.02995e+09 | 523104 | 0.281013 | 3(Loss) | true |
