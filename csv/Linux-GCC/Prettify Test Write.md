
----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 5344.2 | 0.428313 | 6569.27ms | 699405 | 40 | 1.14307e+07 | 124809 | 0.576596 | 0.463158 | 1(Win) | true |
| Glaze | 3421.56 | 0.354833 | 5114.82ms | 699405 | 30 | 1.43542e+07 | 194942 | 0.461937 | 0.723487 | 2(Loss) | true |
| simdjson (ondemand) | 2601.81 | 0.171927 | 7257.9ms | 767297 | 80 | 1.8705e+07 | 281247 | 0.24191 | 0.951412 | 3(Loss) | true |
