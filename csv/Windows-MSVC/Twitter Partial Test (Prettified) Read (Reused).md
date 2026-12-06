
----
### Twitter Partial Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 8500.33 | 0.157949 | 7386.32ms | 631514 | 1280 | 1.60302e+07 | 70851.2 | 0.219388 | 0.291118 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 8470.1 | 0.21734 | 7501.49ms | 631514 | 640 | 1.52844e+07 | 71104.1 | 0.967819 | 0.292164 | 1(Tie) | true |
| simdjson (ondemand) | 4056.29 | 0.0991355 | 7760.83ms | 631514 | 1280 | 2.77316e+07 | 148475 | 0.0536468 | 0.61019 | 3(Loss) | true |
| Glaze | 3240.74 | 0.248241 | 9633.97ms | 631514 | 160 | 3.40521e+07 | 185840 | 0.0920643 | 0.763867 | 4(Loss) | true |
