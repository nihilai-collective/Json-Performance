
----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2771.28 | 0.0803267 | 4656.97ms | 108313 | 2560 | 2.29488e+06 | 37273.4 | 0.0340295 | 1.81411 | 7.74706 | 1.54661 | 0.00249038 | 1.12774e-05 | 6.39784e-06 | 1(Win) | true |
| Glaze | 2575.5 | 0.125971 | 4969.21ms | 108313 | 2560 | 6.53466e+06 | 40106.9 | 0.00729646 | 1.95469 | 9.82323 | 1.71743 | 0.00261005 | 9.56069e-06 | 4.811e-06 | 2(Loss) | true |
| Jsonifier (two-stage) | 2183.73 | 0.100563 | 5665.98ms | 108313 | 1280 | 2.89636e+06 | 47302.2 | 0.0710713 | 2.28832 | 11.2829 | 1.9218 | 0.00260072 | 1.04154e-05 | 5.35197e-06 | 3(Loss) | true |
| simdjson (ondemand) | 738.41 | 0.0896895 | 7598.16ms | 108313 | 1280 | 2.01493e+07 | 139889 | 0.51049 | 6.75218 | 30.2684 | 4.26259 | 0.00332044 | 2.23672e-05 | 1.03794e-05 | 4(Loss) | true |
