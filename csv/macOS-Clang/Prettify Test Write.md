
----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3387.23 | 0.0551762 | 5093.27ms | 699405 | 1280 | 1.51106e+07 | 196917 | 0.163482 | 1(Win) | true |
| Glaze | 2505.19 | 0.143802 | 7015.31ms | 699405 | 640 | 9.3818e+07 | 266249 | 0.295118 | 2(Loss) | true |
| simdjson (ondemand) | 1627.48 | 0.0862013 | 5860.82ms | 767297 | 320 | 4.80698e+07 | 449622 | 0.0315214 | 3(Loss) | true |
