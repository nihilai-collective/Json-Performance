
----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3957.48 | 0.0841998 | 1398.43ms | 25388 | 4890 | 129763 | 6118.01 | 0.139071 | 1.28131 | 5.84721 | 1.12096 | 0.00279855 | 1.75678e-05 | 6.6695e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 3408.96 | 0.0650131 | 1505.17ms | 25388 | 4890 | 104261 | 7102.42 | 0.0687258 | 1.48433 | 7.32441 | 1.13735 | 0.00291657 | 1.68912e-05 | 6.03315e-06 | 2(Loss) | true |
| Glaze | 2587.26 | 0.0722303 | 1722.65ms | 25388 | 2560 | 116965 | 9358.12 | 0.23571 | 1.9594 | 9.11545 | 1.7782 | 0.00477977 | 1.56324e-05 | 4.53893e-06 | 3(Loss) | true |
| simdjson (ondemand) | 2307.13 | 0.203885 | 1852.05ms | 25388 | 320 | 146498 | 10494.4 | 0.0812277 | 2.19945 | 9.69564 | 1.50713 | 0.00331973 | 1.34168e-05 | 3.69269e-06 | 4(Loss) | true |
