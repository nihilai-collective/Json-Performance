
----
### Marine IK Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 2758.7 | 0.203837 | 8806.41ms | 7351818 | 30 | 8.0513e+08 | 2.5415e+06 | 0.280502 | 0.897425 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 2742.23 | 0.441628 | 8806.87ms | 7351818 | 30 | 3.82488e+09 | 2.55677e+06 | 0.258831 | 0.902777 | 1(Tie) | true |
| simdjson (reflection) | 2565.93 | 0.17324 | 9414.05ms | 7351818 | 30 | 6.72226e+08 | 2.73243e+06 | 0.921858 | 0.964853 | 3(Loss) | true |
| simdjson (ondemand) | 2053.25 | 0.185567 | 5507.9ms | 7351818 | 30 | 1.20456e+09 | 3.4147e+06 | 0.252982 | 1.20577 | 4(Loss) | true |
| Glaze | 2022.39 | 0.108297 | 5686.23ms | 7351818 | 80 | 1.12768e+09 | 3.46681e+06 | 0.117222 | 1.22415 | 5(Loss) | true |
