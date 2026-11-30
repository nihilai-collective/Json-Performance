
----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3152.24 | 0.530623 | 5731.51ms | 699405 | 40 | 5.04256e+07 | 211597 | 0.00201637 | 1(Win) | true |
| Glaze | 2193.22 | 0.226914 | 7813.73ms | 699405 | 640 | 3.04787e+08 | 304122 | 0.237309 | 2(Loss) | true |
| simdjson (ondemand) | 1404.8 | 0.508429 | 6333.89ms | 767297 | 160 | 1.12222e+09 | 520893 | 4.41914 | 3(Loss) | true |
