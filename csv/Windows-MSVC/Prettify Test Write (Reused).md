
----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 4032.69 | 0.0946804 | 8568.36ms | 699405 | 2560 | 6.27809e+07 | 165399 | 0.391825 | 0.613792 | 1(Win) | true |
| Glaze | 2827.34 | 0.172565 | 6109.45ms | 699405 | 320 | 5.30344e+07 | 235913 | 0.12925 | 0.875543 | 2(Loss) | true |
| simdjson (ondemand) | 1314.69 | 0.702798 | 7161.31ms | 767297 | 40 | 6.12068e+08 | 556595 | 2.20816 | 1.88248 | 3(Loss) | true |
