
----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 924.425 | 0.0542828 | 475.043ms | 4604 | 80 | 531.792 | 4749.68 | 0.218484 | 2.6626 | 1(Win) | true |
| Jsonifier (two-stage) | 801.796 | 0.128254 | 551.567ms | 4604 | 30 | 1479.82 | 5476.1 | 0.345763 | 3.07229 | 2(Loss) | true |
| Glaze | 648.281 | 0.350421 | 691.548ms | 4604 | 320 | 180250 | 6772.86 | 0.892795 | 3.80395 | 3(Loss) | true |
| simdjson (ondemand) | 523.075 | 0.107108 | 840.873ms | 4604 | 4890 | 395271 | 8394.04 | 0.0715552 | 4.7181 | 4(Loss) | true |
