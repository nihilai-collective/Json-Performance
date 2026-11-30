
----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 5342.61 | 0.500641 | 6673.92ms | 699405 | 40 | 1.56266e+07 | 124846 | 0.475377 | 0.463275 | 1(Win) | true |
| Glaze | 3300.52 | 0.109937 | 5245.42ms | 699405 | 160 | 7.89774e+06 | 202091 | 0.682136 | 0.750021 | 2(Loss) | true |
| simdjson (ondemand) | 2592.35 | 0.19989 | 7336.05ms | 767297 | 80 | 2.54689e+07 | 282273 | 0.146319 | 0.954922 | 3(Loss) | true |
