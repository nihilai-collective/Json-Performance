
----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Glaze | 2756.76 | 0.266076 | 6206.37ms | 699405 | 160 | 6.63119e+07 | 241952 | 0.427002 | 0.897971 | 1(Win) | true |
| Jsonifier | 2396.07 | 0.345618 | 7504.42ms | 699405 | 320 | 2.9621e+08 | 278374 | 0.102612 | 1.03283 | 2(Loss) | true |
| simdjson (ondemand) | 1353.35 | 0.275798 | 7086.15ms | 767297 | 320 | 7.11605e+08 | 540696 | 0.162143 | 1.82907 | 3(Loss) | true |
