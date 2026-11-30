
----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1010.74 | 0.339641 | 5169.75ms | 53331 | 2560 | 7.4775e+07 | 50319.7 | 0.625617 | 2.44765 | 1(Win) | true |
| Jsonifier (two-stage) | 906.087 | 0.415537 | 5699.49ms | 53331 | 1280 | 6.96386e+07 | 56132 | 0.0171222 | 2.73023 | 2(Loss) | true |
| Glaze | 883.624 | 0.181363 | 5738.4ms | 53331 | 2560 | 2.78974e+07 | 57558.9 | 0.109043 | 2.80001 | 3(Loss) | true |
| simdjson (ondemand) | 631.374 | 0.146132 | 8307.15ms | 53331 | 1280 | 1.77373e+07 | 80555.1 | 0.101632 | 3.91958 | 4(Loss) | true |
