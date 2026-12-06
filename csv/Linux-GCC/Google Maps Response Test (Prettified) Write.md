
----
### Google Maps Response Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 32614.3 | 0.247162 | 93.895ms | 31235 | 4890 | 24919.4 | 913.341 | 0.167023 | 0.0737867 | 1(Win) | true |
| Glaze | 5736.74 | 0.082892 | 529.496ms | 31235 | 30 | 555.776 | 5192.5 | 0.115418 | 0.429457 | 2(Loss) | true |
| simdjson (reflection) | 597.354 | 0.181314 | 5086.47ms | 31235 | 160 | 1.30798e+06 | 49866.6 | 0.0699628 | 4.14253 | 3(Loss) | true |
