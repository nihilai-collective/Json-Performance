
----
### Google Maps Response Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 12389.5 | 0.0775926 | 36.2565ms | 4390 | 320 | 21.9996 | 337.919 | 0.220583 | 0.183547 | 1(Win) | true |
| simdjson (reflection) | 10376.8 | 0.154882 | 42.7741ms | 4390 | 80 | 31.2391 | 403.462 | 0.0340916 | 0.222295 | 2(Loss) | true |
| Glaze | 3626.83 | 0.103148 | 118.599ms | 4390 | 80 | 113.42 | 1154.35 | 0.0129926 | 0.666629 | 3(Loss) | true |
