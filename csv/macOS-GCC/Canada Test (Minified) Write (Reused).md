
----
### Canada Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| simdjson (reflection) | 2149.73 | 0.168549 | 6723.43ms | 2090326 | 40 | 9.77177e+07 | 927322 | 1.16011 | 1(Win) | true |
| Glaze | 1812.87 | 0.32123 | 7427.19ms | 2090234 | 320 | 3.99245e+09 | 1.09958e+06 | 0.562918 | 2(Loss) | true |
| Jsonifier | 1640.14 | 0.11905 | 7842.13ms | 2090326 | 30 | 6.28124e+07 | 1.21544e+06 | 3.11469 | 3(Loss) | true |
