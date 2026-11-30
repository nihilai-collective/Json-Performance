
----
### CitmCatalog Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 17876 | 1.17978 | 7578.6ms | 1439562 | 40 | 3.28386e+07 | 76800 | 0.552486 | 1(Win) | true |
| Glaze | 3821.7 | 1.15657 | 9004.59ms | 1439584 | 30 | 5.17879e+08 | 359236 | 0.432819 | 2(Loss) | true |
| simdjson (reflection) DID NOT CONVERGE | 284.07 | 1.54986 | 6751.51ms | 1439562 | 40 | 2.24418e+11 | 4.83288e+06 | 7.76936 | -(Loss) | false |
