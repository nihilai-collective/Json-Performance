
----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 2303.29 | 0.149735 | 5123.01ms | 7351818 | 80 | 1.66199e+09 | 3.04401e+06 | 0.177133 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 2289.64 | 0.413422 | 5114.86ms | 7351818 | 40 | 6.41064e+09 | 3.06216e+06 | 0.250592 | 1(Tie) | true |
| simdjson (reflection) | 1745.7 | 0.819442 | 6419.57ms | 7351818 | 30 | 3.24943e+10 | 4.01629e+06 | 2.68192 | 3(Loss) | true |
| simdjson (ondemand) | 1672.42 | 0.712868 | 6748.74ms | 7351818 | 80 | 7.14508e+10 | 4.19227e+06 | 4.2482 | 4(Loss) | true |
| Glaze | 1428.74 | 0.811269 | 7709.61ms | 7351818 | 80 | 1.26795e+11 | 4.90729e+06 | 3.43582 | 5(Loss) | true |
