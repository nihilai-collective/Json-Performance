
----
### Canada Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 5932.12 | 0.033997 | 6818.82ms | 6661989 | 160 | 2.12124e+07 | 1.07101e+06 | 0.196954 | 0.417335 | 1(Win) | true |
| Glaze | 3587.04 | 0.026414 | 5548.34ms | 6661897 | 80 | 1.75098e+07 | 1.77118e+06 | 0.14221 | 0.690188 | 2(Loss) | true |
| simdjson (reflection) | 456.05 | 0.110058 | 9807.59ms | 6661989 | 30 | 7.05257e+09 | 1.39313e+07 | 0.149248 | 5.42873 | 3(Loss) | true |
