
----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3438.52 | 0.078368 | 10031.5ms | 699405 | 640 | 1.47902e+07 | 193980 | 0.0689833 | 1(Win) | true |
| Glaze | 2520.23 | 0.0653115 | 6835.68ms | 699405 | 1280 | 3.82444e+07 | 264661 | 0.0831823 | 2(Loss) | true |
| simdjson (ondemand) | 1636.66 | 0.0400085 | 5798.37ms | 767297 | 640 | 2.04783e+07 | 447100 | 0.555649 | 3(Loss) | true |
