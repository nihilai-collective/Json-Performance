
----
### Canada Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 5913.07 | 0.101923 | 6908.91ms | 6661989 | 40 | 4.79721e+07 | 1.07446e+06 | 0.00705187 | 0.418691 | 1(Win) | true |
| Glaze DID NOT CONVERGE | 3335.98 | 0.0627671 | 6022.48ms | 6661897 | 40 | 5.71574e+07 | 1.90447e+06 | 2.59749 | 0.742126 | -(Loss) | false |
| simdjson (reflection) | 459.248 | 0.288486 | 9738.6ms | 6661989 | 40 | 6.37124e+10 | 1.38343e+07 | 0.684625 | 5.39087 | 3(Loss) | true |
