
----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 4976.17 | 0.163556 | 6993.26ms | 699405 | 160 | 7.68989e+06 | 134040 | 0.235693 | 0.497423 | 1(Win) | true |
| Glaze | 3377.8 | 0.124222 | 5066.68ms | 699405 | 160 | 9.62726e+06 | 197467 | 0.318632 | 0.732862 | 2(Loss) | true |
| simdjson (ondemand) | 2625.89 | 0.0813632 | 6996.94ms | 767297 | 320 | 1.64505e+07 | 278668 | 0.253048 | 0.942691 | 3(Loss) | true |
