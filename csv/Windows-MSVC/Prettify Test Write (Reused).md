
----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3728.15 | 0.0496223 | 9093.31ms | 699405 | 1280 | 1.00887e+07 | 178911 | 0.167832 | 0.81514 | 1(Win) | true |
| Glaze | 2782.83 | 0.0446588 | 6092.27ms | 699405 | 1280 | 1.46659e+07 | 239685 | 0.0983373 | 1.0921 | 2(Loss) | true |
| simdjson (ondemand) | 1467.69 | 0.158931 | 6347.7ms | 767297 | 160 | 1.00459e+08 | 498572 | 0.0181736 | 2.06993 | 3(Loss) | true |
