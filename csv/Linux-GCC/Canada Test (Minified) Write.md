
----
### Canada Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1911.42 | 0.0353119 | 6646.1ms | 2090326 | 160 | 2.1701e+07 | 1.04294e+06 | 0.078345 | 1.29524 | 1(Win) | true |
| Glaze | 1391.97 | 0.0571032 | 9069.8ms | 2090234 | 80 | 5.34982e+07 | 1.43207e+06 | 0.0971794 | 1.7786 | 2(Loss) | true |
| simdjson (reflection) | 1261.23 | 0.041066 | 9996.25ms | 2090326 | 30 | 1.26394e+07 | 1.5806e+06 | 0.0789984 | 1.96297 | 3(Loss) | true |
