[Unit]
Description=Gromox HTTP service
Documentation=man:http(8gx)
After=mariadb.service mysql.service

[Service]
Type=simple
ExecStart=@libexecdir@/gromox/http
ExecReload=/bin/kill -HUP $MAINPID
Restart=on-failure
RestartSec=5
ProtectSystem=yes
TasksMax=infinity
LimitNPROC=infinity

[Install]
WantedBy=multi-user.target
