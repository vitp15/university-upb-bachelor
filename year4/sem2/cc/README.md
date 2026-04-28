# Vadim Plamadeala 324C4

To forward port to my local machine and see all things in server I used this in my ssh config: `EnableEscapeCommandline yes`
And then every time when i want to export a port i press `Enter ~ C` with  
`-L port_on_local_machine:ip_of_server_from_remote_machine:port_on_remote_machine` to forward the port.  
(It can be done as well with `ssh -J fep -L 8080:127.0.0.1:8080 -i ~/.ssh/id_fep  student@10.9.X.Y`)

### Headlamp
I used headlamp for comodity to vissualy see all the things in my cluster. It can be accesed on virtual machine (used service for this) on
172.18.0.2:30080 (to export it I used `-L 30080:localhost:8080`)  
To create token: `kubectl create token my-headlamp --namespace headlamp`

### Gitea
Gitea can be accesed on virtual machine (used service for this) on 172.18.0.2:30081  
I used a service to export gitea on port 30081 on virtual machine, and then I forwarded it to my local machine on port 3010.  
(to export it I used `-L 3010:172.18.0.2:30081`) I used 3010 because 3000 is already used on my laptop, you can use what port you want.  
(check main pod are running with `kubectl get pods -n gitea`)  
user: user: vitp15, \*\*\*poi\*\*\*

### ArgoCD
To forward: `kubectl port-forward service/argocd-server -n argocd 8080:443`  
Then I forwarded it to my local machine: `-L 8080:localhost:8080`  
To login to argocd in cli: `argocd login localhost:8080 --username admin --password $(kubectl get secret argocd-initial-admin-secret -n argocd   -o jsonpath="{.data.password}" | base64 -d && echo) --insecure`  
To get password for argocd: `kubectl get secret argocd-initial-admin-secret -n argocd   -o jsonpath="{.data.password}" | base64 -d && echo`

### Nginx deployment (cloude courses)
They are exported by a service on port 30083 (nginx-deployment) and then I forwarded it to my local machine on port 3081  
(to export it I used `-L 3081:172.18.0.2:30083`)

> How i made all tasks (and also how to reproduce infrastucture from 0 you can see in the pdf file)
