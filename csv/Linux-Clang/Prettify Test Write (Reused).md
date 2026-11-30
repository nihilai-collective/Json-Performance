
----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 5632 | 0.185874 | 6078.78ms | 699405 | 320 | 1.55067e+07 | 118431 | 0.241998 | 0.439479 | 1(Win) | true |
| Glaze | 3598.91 | 0.109723 | 9535.99ms | 699405 | 640 | 2.6466e+07 | 185335 | 0.662175 | 0.687818 | 2(Loss) | true |
| simdjson (ondemand) | 2376.96 | 0.216504 | 7926.69ms | 767297 | 30 | 1.3327e+07 | 307852 | 0.010426 | 1.04144 | 3(Loss) | true |
