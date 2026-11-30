
----
### Canada Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1419.33 | 0.0779295 | 9020.33ms | 2090326 | 30 | 3.59406e+07 | 1.40453e+06 | 0.122442 | 1.7443 | 1(Win) | true |
| Glaze | 1302.4 | 0.068127 | 9740.92ms | 2090234 | 80 | 8.69827e+07 | 1.53057e+06 | 0.410981 | 1.90079 | 2(Loss) | true |
| simdjson (reflection) | 1189.11 | 0.110347 | 5316.18ms | 2090326 | 40 | 1.36888e+08 | 1.67646e+06 | 0.280094 | 2.08201 | 3(Loss) | true |
