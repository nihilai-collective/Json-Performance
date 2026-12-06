
----
### Random Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 13212.2 | 0.0507718 | 4064.86ms | 461466 | 1280 | 366087 | 33309.2 | 0.186602 | 0.387709 | 2.08716 | 0.147573 | 1.2611e-05 | 7.02415e-06 | 6.42484e-06 | 1(Win) | true |
| simdjson (stage-1) | 11664 | 0.0260452 | 4499.35ms | 461466 | 4890 | 472227 | 37730.5 | 0.0432241 | 0.440209 | 2.14087 | 0.0920285 | 9.48741e-06 | 3.75747e-06 | 2.10364e-06 | 2(Loss) | true |
