
----
### Marine IK Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 2504.7 | 0.255203 | 8691.01ms | 7351818 | 40 | 2.04132e+09 | 2.79924e+06 | 0.187951 | 0.988433 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 2488.84 | 0.601083 | 8811.87ms | 7351818 | 40 | 1.14689e+10 | 2.81707e+06 | 0.540048 | 0.994647 | 1(Tie) | true |
| simdjson (reflection) | 2260.73 | 0.182822 | 9587.68ms | 7351818 | 40 | 1.28591e+09 | 3.10131e+06 | 0.976359 | 1.09506 | 3(Loss) | true |
| simdjson (ondemand) | 1891.13 | 0.0903634 | 5529.35ms | 7351818 | 80 | 8.97885e+08 | 3.70743e+06 | 0.0846849 | 1.30911 | 4(Loss) | true |
| Glaze | 1843.63 | 0.149153 | 5683.69ms | 7351818 | 80 | 2.57391e+09 | 3.80295e+06 | 1.03741 | 1.34279 | 5(Loss) | true |
