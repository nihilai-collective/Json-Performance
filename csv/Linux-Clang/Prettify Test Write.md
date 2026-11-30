
----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 4583.26 | 0.285571 | 7856.95ms | 699405 | 160 | 2.76349e+07 | 145531 | 0.108876 | 1.09595 | 4.23911 | 0.716087 | 0.00409896 | 0.000497092 | 2.36808e-06 | 1(Win) | true |
| Glaze | 3505.17 | 0.114802 | 5090.42ms | 699405 | 320 | 1.52718e+07 | 190292 | 0.208082 | 1.43559 | 5.22154 | 1.16244 | 0.00255145 | 0.00102963 | 3.51191e-06 | 2(Loss) | true |
| simdjson (ondemand) | 2245.23 | 0.0927377 | 8591.7ms | 767297 | 640 | 5.84654e+07 | 325914 | 0.0069607 | 2.23173 | 8.64783 | 1.18017 | 0.00304749 | 0.100958 | 1.45621e-05 | 3(Loss) | true |
