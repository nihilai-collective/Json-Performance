
----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3054.67 | 0.218476 | 5609.37ms | 699405 | 320 | 7.28264e+07 | 218356 | 0.213871 | 1(Win) | true |
| Glaze | 2385.35 | 0.306821 | 7668.02ms | 699405 | 160 | 1.17772e+08 | 279626 | 0.77034 | 2(Loss) | true |
| simdjson (ondemand) | 1640.22 | 0.355586 | 5900.49ms | 767297 | 30 | 7.54981e+07 | 446131 | 0.625356 | 3(Loss) | true |
