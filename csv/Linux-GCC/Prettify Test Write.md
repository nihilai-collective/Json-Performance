
----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 5114.94 | 0.153792 | 6850.97ms | 699405 | 320 | 1.28704e+07 | 130403 | 0.0265213 | 0.483923 | 1(Win) | true |
| Glaze | 3254.63 | 0.238482 | 5497.42ms | 699405 | 30 | 7.16618e+06 | 204940 | 0.68029 | 0.760595 | 2(Loss) | true |
| simdjson (ondemand) | 2750.94 | 0.254522 | 6892.22ms | 767297 | 320 | 1.46678e+08 | 266000 | 0.107473 | 0.899856 | 3(Loss) | true |
