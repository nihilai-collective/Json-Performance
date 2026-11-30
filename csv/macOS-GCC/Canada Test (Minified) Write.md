
----
### Canada Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| simdjson (reflection) DID NOT CONVERGE | 1801.05 | 0.451319 | 6557.17ms | 2090326 | 40 | 9.98166e+08 | 1.10685e+06 | 5.16016 | -(Win) | false |
| Jsonifier | 1601.49 | 0.842215 | 7884.71ms | 2090326 | 30 | 3.29722e+09 | 1.24477e+06 | 0.228805 | 2(Loss) | true |
| Glaze | 1441.28 | 1.23166 | 8127.87ms | 2090234 | 30 | 8.70545e+09 | 1.38307e+06 | 0.819223 | 3(Loss) | true |
