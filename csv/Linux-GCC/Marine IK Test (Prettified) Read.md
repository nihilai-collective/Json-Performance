
----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 2796.73 | 0.102843 | 7744.73ms | 7351818 | 80 | 5.31776e+08 | 2.50694e+06 | 1.18277 | 0.885161 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 2776 | 0.369531 | 7889.69ms | 7351818 | 160 | 1.39371e+10 | 2.52566e+06 | 0.583281 | 0.891836 | 1(Tie) | true |
| simdjson (reflection) | 2416.84 | 0.205261 | 8971.52ms | 7351818 | 160 | 5.67317e+09 | 2.901e+06 | 1.10231 | 1.02436 | 3(Loss) | true |
| Glaze | 2035.56 | 0.106846 | 5189.89ms | 7351818 | 80 | 1.08351e+09 | 3.44439e+06 | 0.259067 | 1.21622 | 4(Loss) | true |
| simdjson (ondemand) | 1991.13 | 0.309906 | 5235.59ms | 7351818 | 40 | 4.76333e+09 | 3.52124e+06 | 1.44572 | 1.24332 | 5(Loss) | true |
