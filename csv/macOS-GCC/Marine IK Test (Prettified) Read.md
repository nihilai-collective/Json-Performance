
----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 1933.79 | 1.09379 | 5742.75ms | 7351818 | 30 | 4.71807e+10 | 3.62565e+06 | 0.407856 | 1(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 1907.47 | 0.835718 | 5720.55ms | 7351818 | 40 | 3.77446e+10 | 3.67568e+06 | 1.55464 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1897.08 | 0.49692 | 5878.75ms | 7351818 | 30 | 1.01184e+10 | 3.69581e+06 | 4.10798 | 1(Tie) | true |
| Glaze | 1577.27 | 0.718737 | 7059.08ms | 7351818 | 80 | 8.16602e+10 | 4.44519e+06 | 1.58046 | 4(Loss) | true |
| simdjson (ondemand) | 1366.58 | 1.26982 | 7471ms | 7351818 | 40 | 1.6977e+11 | 5.1305e+06 | 0.0695725 | 5(Loss) | true |
