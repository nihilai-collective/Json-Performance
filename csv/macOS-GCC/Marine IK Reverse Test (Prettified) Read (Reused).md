
----
### Marine IK Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 2106.35 | 0.876974 | 5893.79ms | 7351818 | 30 | 2.55636e+10 | 3.32861e+06 | 0.312712 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 2052.21 | 1.00978 | 5972.6ms | 7351818 | 30 | 3.57044e+10 | 3.41644e+06 | 0.9483 | 1(Tie) | true |
| simdjson (reflection) | 1845.11 | 1.16502 | 5869.99ms | 7351818 | 30 | 5.87941e+10 | 3.7999e+06 | 0.217357 | 3(Loss) | true |
| simdjson (ondemand) | 1776.68 | 0.448991 | 6756.5ms | 7351818 | 80 | 2.51151e+10 | 3.94625e+06 | 0.12634 | 4(Loss) | true |
| Glaze | 1580.49 | 1.74302 | 7171.13ms | 7351818 | 30 | 1.79363e+11 | 4.43613e+06 | 2.00174 | 5(Loss) | true |
