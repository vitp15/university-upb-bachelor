import tkinter as tk
from tkinter import ttk, messagebox
import oracledb

DB_USER = "student"
DB_PASS = "student"
DB_DSN  = "localhost:1521/XE"

class MoneyManagerApp(tk.Tk):
    def __init__(self):
        super().__init__()
        self.title("Money Manager")
        self.geometry("1200x750")
        
        try:
            self.conn = oracledb.connect(user=DB_USER, password=DB_PASS, dsn=DB_DSN)
            self.conn.autocommit = True
        except Exception as e:
            messagebox.showerror("Eroare", f"Conexiune esuata:\n{e}")
            self.destroy()
            return

        # Notebook (Taburi)
        self.notebook = ttk.Notebook(self)
        self.notebook.pack(fill='both', expand=True, padx=10, pady=10)

        self.tab_dash = ttk.Frame(self.notebook)
        self.tab_inc_exp = ttk.Frame(self.notebook)
        self.tab_trans = ttk.Frame(self.notebook)
        self.tab_rep = ttk.Frame(self.notebook)

        self.notebook.add(self.tab_dash, text='Panou Principal')
        self.notebook.add(self.tab_inc_exp, text='Adaugă Venit/Cheltuială')
        self.notebook.add(self.tab_trans, text='Adaugă Transfer')
        self.notebook.add(self.tab_rep, text='Rapoarte')

        self.setup_dashboard()
        self.setup_add_inc_exp()
        self.setup_add_transfer()
        self.setup_reports()
        
        self.refresh_data()

    # --- 1. DASHBOARD ---
    def setup_dashboard(self):
        f_left = ttk.Frame(self.tab_dash)
        f_left.pack(side="left", fill="both", expand=True, padx=5, pady=5)
        
        ttk.Label(f_left, text="Conturile Mele", font=("Arial", 12, "bold")).pack(pady=5)
        self.tree_acc = ttk.Treeview(f_left, columns=("n", "s", "c"), show="headings", height=25)
        self.tree_acc.heading("n", text="Cont"); self.tree_acc.column("n", width=150)
        self.tree_acc.heading("s", text="Sold"); self.tree_acc.column("s", width=80)
        self.tree_acc.heading("c", text="Moneda"); self.tree_acc.column("c", width=60)
        self.tree_acc.pack(fill="both", expand=True)

        f_right = ttk.Frame(self.tab_dash)
        f_right.pack(side="right", fill="both", expand=True, padx=5, pady=5)
        
        ttk.Label(f_right, text="Tranzacții (Venituri & Cheltuieli)", font=("Arial", 10, "bold")).pack()
        self.tree_hist = ttk.Treeview(f_right, columns=("t", "d", "s", "c", "dt"), show="headings", height=12)
        self.tree_hist.heading("t", text="Tip"); self.tree_hist.column("t", width=80)
        self.tree_hist.heading("d", text="Descriere"); self.tree_hist.column("d", width=200)
        self.tree_hist.heading("s", text="Suma"); self.tree_hist.column("s", width=80)
        self.tree_hist.heading("c", text="Cont"); self.tree_hist.column("c", width=100)
        self.tree_hist.heading("dt", text="Data"); self.tree_hist.column("dt", width=120)
        self.tree_hist.pack(fill="both", expand=True, pady=(0, 15))

        ttk.Label(f_right, text="Transferuri (Interne)", font=("Arial", 10, "bold")).pack()
        self.tree_tr = ttk.Treeview(f_right, columns=("d", "s", "src", "dst", "dt"), show="headings", height=8)
        self.tree_tr.heading("d", text="Descriere"); self.tree_tr.column("d", width=150)
        self.tree_tr.heading("s", text="Suma"); self.tree_tr.column("s", width=80)
        self.tree_tr.heading("src", text="Din Contul"); self.tree_tr.column("src", width=100)
        self.tree_tr.heading("dst", text="In Contul"); self.tree_tr.column("dst", width=100)
        self.tree_tr.heading("dt", text="Data"); self.tree_tr.column("dt", width=120)
        self.tree_tr.pack(fill="both", expand=True)

        ttk.Button(self.tab_dash, text="Reîmprospătează Datele", command=self.refresh_data).pack(side="bottom", pady=5)

    def setup_add_inc_exp(self):
        f = ttk.Frame(self.tab_inc_exp); f.place(relx=0.5, rely=0.4, anchor="center")
        
        ttk.Label(f, text="Operatiune:").grid(row=0, column=0, pady=5)
        self.v_type = tk.StringVar(value="EXPENSE")
        cb = ttk.Combobox(f, textvariable=self.v_type, values=["EXPENSE", "INCOME"], state="readonly")
        cb.grid(row=0, column=1); cb.bind("<<ComboboxSelected>>", self.load_cats)
        
        ttk.Label(f, text="Descriere:").grid(row=1, column=0, pady=5)
        self.e_desc = ttk.Entry(f, width=30); self.e_desc.grid(row=1, column=1)
        
        ttk.Label(f, text="Suma:").grid(row=2, column=0, pady=5)
        self.e_sum = ttk.Entry(f, width=30); self.e_sum.grid(row=2, column=1)
        
        ttk.Label(f, text="Cont:").grid(row=3, column=0, pady=5)
        self.cb_acc = ttk.Combobox(f, state="readonly", width=27); self.cb_acc.grid(row=3, column=1)
        
        ttk.Label(f, text="Categorie:").grid(row=4, column=0, pady=5)
        self.cb_cat = ttk.Combobox(f, state="readonly", width=27); self.cb_cat.grid(row=4, column=1)
        
        ttk.Button(f, text="Salvează", command=self.save_inc_exp).grid(row=5, columnspan=2, pady=20)

    def setup_add_transfer(self):
        f = ttk.Frame(self.tab_trans); f.place(relx=0.5, rely=0.4, anchor="center")
        
        ttk.Label(f, text="Din Contul:").grid(row=0, column=0, pady=5)
        self.cb_src = ttk.Combobox(f, state="readonly", width=27); self.cb_src.grid(row=0, column=1)
        
        ttk.Label(f, text="In Contul:").grid(row=1, column=0, pady=5)
        self.cb_dst = ttk.Combobox(f, state="readonly", width=27); self.cb_dst.grid(row=1, column=1)
        
        ttk.Label(f, text="Suma:").grid(row=2, column=0, pady=5)
        self.e_tr_sum = ttk.Entry(f, width=30); self.e_tr_sum.grid(row=2, column=1)
        
        ttk.Label(f, text="Curs (Default 1):").grid(row=3, column=0, pady=5)
        self.e_rate = ttk.Entry(f, width=30); self.e_rate.insert(0, "1"); self.e_rate.grid(row=3, column=1)
        
        ttk.Label(f, text="Notă:").grid(row=4, column=0, pady=5)
        self.e_tr_desc = ttk.Entry(f, width=30); self.e_tr_desc.insert(0, "Transfer"); self.e_tr_desc.grid(row=4, column=1)
        
        ttk.Button(f, text="Efectuează Transfer", command=self.save_transfer).grid(row=5, columnspan=2, pady=20)

    def setup_reports(self):
        f = ttk.Frame(self.tab_rep); f.pack(fill="both", expand=True)
        
        ttk.Label(f, text="Generează Raport:").pack(pady=5)
        self.cb_rep = ttk.Combobox(f, values=[
            "1. Alerta Bugete (Unde am depasit 70%)",
            "2. Top Cheltuieli pe Luna Curenta",
            "3. Analiza Balanta & Cash Flow pe Luna Curenta"
        ], state="readonly", width=50)
        self.cb_rep.pack(pady=5); self.cb_rep.current(0)
        
        ttk.Button(f, text="Arată Raport", command=self.run_report).pack(pady=5)
        
        self.tree_rep = ttk.Treeview(f, show="headings")
        self.tree_rep.pack(fill="both", expand=True, padx=10, pady=10)

    def refresh_data(self):
        cur = self.conn.cursor()
        
        rc = cur.var(oracledb.CURSOR)
        cur.callproc("money_manager.get_accounts", [rc])
        self.acc_map = {}
        
        for i in self.tree_acc.get_children(): self.tree_acc.delete(i)
        
        for r in rc.getvalue():
            # r = [id, name, sum, currency]
            self.acc_map[r[1]] = r[0]
            self.tree_acc.insert("", "end", values=(r[1], f"{r[2]:.2f}", r[3]))
            
        acc_list = list(self.acc_map.keys())
        self.cb_acc['values'] = acc_list
        self.cb_src['values'] = acc_list
        self.cb_dst['values'] = acc_list

        for i in self.tree_hist.get_children(): self.tree_hist.delete(i)
        rc2 = cur.var(oracledb.CURSOR)
        cur.callproc("money_manager.get_history_inc_exp", [rc2])
        for r in rc2.getvalue():
            self.tree_hist.insert("", "end", values=(r[0], r[1], f"{r[2]:.2f}", r[6], r[4]))

        for i in self.tree_tr.get_children(): self.tree_tr.delete(i)
        rc3 = cur.var(oracledb.CURSOR)
        cur.callproc("money_manager.get_history_transfers", [rc3])
        for r in rc3.getvalue():
             self.tree_tr.insert("", "end", values=(r[1], f"{r[2]:.2f}", r[3], r[4], r[5]))
             
        self.load_cats()

    def load_cats(self, e=None):
        cur = self.conn.cursor()
        rc = cur.var(oracledb.CURSOR)
        cur.callproc("money_manager.get_categories", [self.v_type.get(), rc])
        self.cat_map = {}
        for r in rc.getvalue():
            # r = [id, name]
            self.cat_map[r[1]] = r[0]
            
        self.cb_cat['values'] = list(self.cat_map.keys())
        if self.cat_map: 
            self.cb_cat.current(0)
        else:
            self.cb_cat.set('')

    def save_inc_exp(self):
        try:
            cur = self.conn.cursor()
            args = [self.e_desc.get(), float(self.e_sum.get()), self.acc_map[self.cb_acc.get()], self.cat_map[self.cb_cat.get()]]
            if self.v_type.get() == "INCOME":
                cur.callproc("money_manager.add_income", args)
            else:
                cur.callproc("money_manager.add_expense", args)
            messagebox.showinfo("Succes", "Salvat!"); self.refresh_data()
        except Exception as e: messagebox.showerror("Err", str(e))

    def save_transfer(self):
        try:
            src = self.acc_map[self.cb_src.get()]
            dst = self.acc_map[self.cb_dst.get()]
            if src == dst: raise ValueError("Conturile trebuie sa difere!")
            
            cur = self.conn.cursor()
            args = [src, dst, float(self.e_tr_sum.get()), float(self.e_rate.get()), self.e_tr_desc.get()]
            cur.callproc("money_manager.add_transfer", args)
            messagebox.showinfo("Succes", "Transfer realizat!"); self.refresh_data()
        except Exception as e: messagebox.showerror("Err", str(e))

    def run_report(self):
        idx = self.cb_rep.current()
        cur = self.conn.cursor()
        rc = cur.var(oracledb.CURSOR)
        self.tree_rep.delete(*self.tree_rep.get_children())
        
        cols = []
        if idx == 0:
            cur.callproc("money_manager.report_budget_alerts", [rc])
            cols = ["Categorie", "Limita", "Consumat", "Depasire"]
        elif idx == 1:
            cur.callproc("money_manager.report_monthly_top", [rc])
            cols = ["Categorie", "Total Cheltuit", "Nr Tranzactii"]
        elif idx == 2:
            cur.callproc("money_manager.report_net_flow", [rc])
            cols = ["Cont", "Valuta", "Total Intrari", "Total Iesiri", "Net Flow"]
            
        self.tree_rep['columns'] = cols
        for c in cols: self.tree_rep.heading(c, text=c); self.tree_rep.column(c, width=120)
        
        for r in rc.getvalue():
            row_vals = []
            for item in r:
                if isinstance(item, float): row_vals.append(f"{item:.2f}")
                else: row_vals.append(item)
            self.tree_rep.insert("", "end", values=row_vals)

if __name__ == "__main__":
    app = MoneyManagerApp()
    app.mainloop()