
----
### Instruments Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 10223.6 | 0.367501 | 991.523ms | 108313 | 1280 | 1.76474e+06 | 10103.6 | 1.17765 | 1(Win) | true |
| simdjson (reflection) | 7617.95 | 2.71336 | 1265.11ms | 108313 | 30 | 4.0609e+06 | 13559.5 | 1.21019 | 2(Loss) | true |
| Glaze | 1492.78 | 1.017 | 6331.68ms | 108313 | 30 | 1.4857e+07 | 69196.8 | 1.05932 | 3(Loss) | true |
