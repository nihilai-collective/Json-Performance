
----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1868.28 | 0.365589 | 4507.24ms | 83958 | 640 | 1.57111e+07 | 42856.8 | 0.0485102 | 1(Win) | true |
| Jsonifier (two-stage) | 1763.76 | 0.152428 | 4658.04ms | 83958 | 4890 | 2.34143e+07 | 45396.5 | 1.45945 | 2(Loss) | true |
| Glaze | 1511.49 | 0.274912 | 5087ms | 83958 | 2560 | 5.42927e+07 | 52973.3 | 0.734374 | 3(Loss) | true |
| simdjson (reflection) | 1464.76 | 0.422384 | 5489.15ms | 83958 | 320 | 1.7059e+07 | 54663.2 | 0.377617 | 4(Loss) | true |
| simdjson (ondemand) | 1235.32 | 0.142713 | 6371.8ms | 83958 | 4890 | 4.18407e+07 | 64815.8 | 0.341277 | 5(Loss) | true |
