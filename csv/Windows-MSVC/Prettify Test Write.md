
----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Glaze | 2805.27 | 0.0520119 | 6089.85ms | 699405 | 1280 | 1.9576e+07 | 237769 | 0.0660658 | 1.08336 | 1(Win) | true |
| Jsonifier | 2319.48 | 0.21177 | 7360.37ms | 699405 | 640 | 2.37348e+08 | 287567 | 0.341198 | 1.30977 | 2(Loss) | true |
| simdjson (ondemand) | 1473.41 | 0.204244 | 6539.24ms | 767297 | 640 | 6.58506e+08 | 496638 | 0.100952 | 2.0618 | 3(Loss) | true |
