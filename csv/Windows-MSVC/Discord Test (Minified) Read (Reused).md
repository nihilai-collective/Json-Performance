
----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1792.48 | 0.479016 | 3652.78ms | 56369 | 160 | 3.30211e+06 | 29990.6 | 0.282132 | 1.38007 | 1(Win) | true |
| Jsonifier (two-stage) | 1246.45 | 0.101436 | 4964.86ms | 56369 | 2560 | 4.89951e+06 | 43128.7 | 0.145671 | 1.98484 | 2(Loss) | true |
| Glaze | 1152.66 | 0.240575 | 5192.2ms | 56369 | 1280 | 1.61134e+07 | 46637.7 | 0.575693 | 2.14658 | 3(Loss) | true |
| simdjson (ondemand) | 949.887 | 0.512161 | 6447.24ms | 56369 | 80 | 6.7211e+06 | 56593.8 | 0.156574 | 2.60542 | 4(Loss) | true |
